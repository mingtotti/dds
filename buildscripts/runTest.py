#!/usr/bin/env python
import argparse
import subprocess
import datetime
from pathlib import Path
import logging
import json
import os
import re
import stat
import glob
import platform
import shutil
import git

# TODO:
# - Update the code to specified revision
# - recompile the executables?

reports_path = 'reports'
log_file_name = 'dds_js_test.log'
single_suite_result_file_name = 'suite_results.log'
LOG_FILE = Path(reports_path + '/' + log_file_name)
SUITE_RESULTS = Path(reports_path + '/' + single_suite_result_file_name)
repo_url = 'http://gitlab.sequoiadb.com/sequoiadb/dds-test.git'
repo_name = 'dds-test'

def parse_arguments():
    parser = argparse.ArgumentParser(description='Script commands')
    subparsers = parser.add_subparsers(dest='command')

    list_parser = subparsers.add_parser('list-suites', help='List all test suites')

    run_parser = subparsers.add_parser('run', help='Run specified test suite')

    run_parser.add_argument('--helpfull', action='store_true', help='Show all help messages '
                                                                    'provided by the resmoke.py script.')

    run_parser.add_argument('--suites', help='Test suites to run, can be a list '
                                             'seperated by a comma, specify all to run all suites. Default: with_server.')

    run_parser.add_argument('-j', '--jobs', type=int, default=10, help='The number of Job instances '
                                                                       'to use. Each instance will receive its own MongoDB deployment to '
                                                                       'dispatch tests to. Default: 10.')

    # run_parser.add_argument('--ddsHome', type=str, help='The path where the DDS is installed.')

    run_parser.add_argument('--installDir', type=str, default='/opt/sequoiadds/bin',
                            help='The directory to install SequoiaDDS '
                                 'to. Default: /opt/sequoiadds/bin.')

    run_parser.add_argument('--dbpathPrefix', type=str, help='The directory which will '
                                                             'contain the dbpaths of any mongod\'s started by resmoke.py or the '
                                                             'tests themselves.')

    run_parser.add_argument('--shellConnString', type=str, help='The connection string to use '
                                                                'an existing DDS deployment.')

    run_parser.add_argument('-s', '--stopOnFailure', action='store_true',
                            help='Stop when test fails. Otherwise, executes all tests in all suites.')

    run_parser.add_argument('--alwaysUseLogFiles', action='store_true',
                            help='Logs server output to a file located in the db path and prevents the cleaning of dbpaths after testing.')

    run_parser.add_argument('--configfile', type=str,
                            help='Execute the use case accorging to the specified json format config file. '
                                 'Other parameters do not take effect when specifying a config file. '
                                 'Suites defaults to all. Execute testFile specified by use case.')

    run_parser.add_argument('--suitesUseRegex', action='store_true',
                            help='Specify that suites support the use of regular expressions.')

    # run_parser.add_argument('--withdocker', action='store_true', help='Run tests with docker')
    # run_parser.add_argument('[TEST_FILES...]', help='Explicit test files to run.')

    args, extra_args = parser.parse_known_args()

    return args, extra_args


def list_suites():
    output = subprocess.check_output(["python3", "buildscripts/resmoke.py", "list-suites"]).decode('utf-8')

    # Also exclude the suites with prefix 'benchmarks'
    suites = [line.strip() for line in output.splitlines() if '[resmoke]' not in line
              and not line.strip().startswith('unittests')
              and not line.strip().startswith('benchmarks')]
    return suites


def generate_run_command(args, extra_args):
    command = ['python3', 'buildscripts/resmoke.py', 'run']

    # set dict environment variables
    os.environ['ICU_DATA'] = "/".join(args.installDir.split("/")[:-1]) + '/dict'

    if not args.stopOnFailure:
        command.append(f'--continueOnFailure')

    if args.alwaysUseLogFiles:
        command.append(f'--alwaysUseLogFiles')

    if args.suites is not None:
        if args.suites == 'all':
            suites = list_suites()
        elif args.suitesUseRegex:
            all_suites = list_suites()
            suites = []
            for suite in args.suites.split(','):
                print("suite: " + suite)
                suites.extend(filter_list_with_regex(suite, all_suites))
            print("suites: " + str(suites))
            # suites = ",".join(suites)
            # print("suites: "+str(suites))
        else:
            suites = args.suites.split(',')

        command.append(f'--suites={",".join(suites)}')

    added_parameters = []
    added_parameters.append('command')
    added_parameters.append('suites')
    added_parameters.append('stopOnFailure')
    added_parameters.append('helpfull')
    added_parameters.append('withdocker')
    added_parameters.append('configfile')
    added_parameters.append('alwaysUseLogFiles')
    added_parameters.append('suitesUseRegex')
    args_dict = vars(args)
    for key, value in args_dict.items():
        if value is not None and key not in added_parameters:
            command.append(f'--{key}={value}')

    # Keep this at the end. It may contain a list of TEST_FILES.
    for extra in extra_args:
        command.append(extra)

    return command


def generate_run_command_through_configfile(data_dict):
    # set dict environment variables
    if 'installDir' in data_dict:
        os.environ['ICU_DATA'] = "/".join(data_dict['installDir'].split("/")[:-1]) + '/dict'
    else:
        os.environ['ICU_DATA'] = "/opt/sequoiadds/dict"

    ignore_suites = get_ignore_suites()

    if 'suites' in data_dict and data_dict['suites'] == 'all':
        suites = list_suites()
        # Filter out suites in ignore_suites
        suites = [item for item in suites if item not in ignore_suites]
        suites = ",".join(suites)
        data_dict['suites'] = suites
        data_dict.pop('suitesUseRegex')
    elif 'suitesUseRegex' in data_dict and data_dict['suitesUseRegex'] is True:
        all_suites = list_suites()
        # Filter suites with regex
        suites_use_regex = data_dict['suites'].split(',')
        suites = []
        for suite in suites_use_regex:
            suites.extend(filter_list_with_regex(suite, all_suites))
        # Filter out suites in ignore_suites
        suites = [item for item in suites if item not in ignore_suites]
        suites = ",".join(suites)
        data_dict['suites'] = suites
        data_dict.pop('suitesUseRegex')

    ignore_str = 'disable_use_log_files'
    command_suites = sorted(data_dict['suites'].split(','), key=lambda suite: custom_sort(suite, ignore_str))
    data_dict.pop('suites')

    command_base = ['python3', 'buildscripts/resmoke.py', 'run']
    if 'dbpathPrefix' in data_dict:
        db_path_prefix = data_dict['dbpathPrefix']
        data_dict.pop('dbpathPrefix')
    else:
        db_path_prefix = '/data/db'

    commands = []
    for suite in command_suites:
        command = command_base.copy()
        command.append(f'--suites={suite}')
        command.append(f'--dbpathPrefix={db_path_prefix + "/" + suite}')
        for key, value in data_dict.items():
            if value is True:
                if 'alwaysUseLogFiles' in key and ignore_str in suite:
                    pass
                else:
                    command.append(f'--{key}')
            elif value is False:
                pass
            elif key == 'testFiles':
                value_list = value.split()
                for item in value_list:
                    command.append(f'{item}')
            else:
                command.append(f'--{key}={value}')
        # override jobs parameter set by user
        if suite == 'ocsp_dds_base' or suite == 'ocsp':
            # concurrent execution is not allowed for ocsp testsuite
            command.append(f'--jobs=1')
        commands.append(command.copy())
    return commands


def convert_json_file_into_dict(json_file):
    with open(json_file, 'r') as file:
        data = json.load(file)

        # convert json file into dict
        if isinstance(data, dict):
            data_dict = data
    return data_dict


def recursive_delete_except_logs(directory):
    """Delete all files and directories in the given directory except for log files."""
    for filename in os.listdir(directory):
        filepath = os.path.join(directory, filename)

        if os.path.isfile(filepath) and not filename.endswith('.log'):
            os.remove(filepath)
        elif os.path.isdir(filepath):
            recursive_delete_except_logs(filepath)


def custom_sort(suite, ignore_str):
    # 如果字符串中包含 ignore_str，排序值设为 1，否则为 0
    return 1 if ignore_str in suite else 0


def filter_list_with_regex(regex_str, input_list):
    regex_pattern = re.compile(regex_str)
    filtered_list = [item for item in input_list if regex_pattern.match(item)]

    return filtered_list


def set_environment_variables(executable_dir):
    path = os.environ['PATH'].split(os.pathsep)
    path.append(executable_dir)
    new_path = os.pathsep.join(path)
    os.environ['PATH'] = new_path


def get_ignore_suites():
    file_path = 'buildscripts/ignore_suites.txt'
    with open(file_path, 'r') as file:
        # 逐行读取文件并保存到列表，忽略空行
        lines = [line.strip() for line in file if line.strip()]
    if lines:
        lines.pop(0)
    return lines


def get_architecture():
    """Return the machine's architecture."""
    return platform.machine()


def run_with_docker(command, args):
    # Check if docker is installed
    try:
        subprocess.run(['docker', '--version'])
    except FileNotFoundError:
        print('Docker is not installed')
        return

    # pull the docker image named dds-test
    # subprocess.run(['docker', 'pull', 'dds-test'])

    # run the docker image, mapping the current directory to /dds, and run the command
    docker_command = ['docker', 'run', '-it', '-v', f'{os.getcwd()}:/dds', '-v',
                      f'{args.ddsHome}/bin:/binpath', 'dds-test']
    docker_command += command
    print(f'Running docker command: ' + ' '.join(docker_command))
    subprocess.run(docker_command)

    # subprocess.run(['docker', 'run', '-it', '-v', f'{os.getcwd()}:/dds', '-v',
    #               f'{args.ddsHome}/bin:binpath' 'dds-test'] + command)

def tail(f, n, offset=0):
    """Reads a n lines from f with an offset of offset lines."""
    avg_line_length = 74
    to_read = n + offset
    while 1:
        try:
            f.seek(-(avg_line_length * to_read), 2)
        except IOError:
            # woops. apparently file is smaller than what we want
            # to step back, go to the beginning instead
            f.seek(0)
        pos = f.tell()
        lines = f.read().decode().splitlines()
        # Complete log reading is guaranteed
        if len(lines) > to_read or pos == 0:
            return lines[-to_read:offset and -offset or None]
        avg_line_length *= 2

def test_if_suite_run_success(lines):
    success = False
    # last line end with "Exiting with code: 0"
    # first line end with "no failures detected."
    if lines[-1].endswith("Exiting with code: 0") and \
       ("Summary of " in lines[-2]) and ("suite: All " in lines[-2]) and \
       ("test(s) passed in " in lines[-2]):
        success = True
    return success

def dump_failed_suite_log(tmp_log_file, final_log_file):
    for line in tmp_log_file:
        final_log_file.write(line.decode())
    return

def run(args, extra_args):
    if args.helpfull:
        command = ['python3', 'buildscripts/resmoke.py', 'run', '--help']
        subprocess.run(command)
        return

    # modify the key file permission to 400
    directory_path = "jstests/libs/"
    pattern = "key*"
    key_file_list = glob.glob(os.path.join(directory_path, pattern))
    for key_file in key_file_list:
        os.chmod(key_file, stat.S_IRUSR)
    
    # set tools environment variables
    parent_dir = os.path.dirname(os.getcwd())
    repo_path = parent_dir + '/' + repo_name
    if not os.path.exists(repo_path):
        repo = git.Repo.clone_from(repo_url, repo_path)

    toolsPath = repo_path + '/engine/jstests/src/bin'
    architecture = get_architecture()
    if "aarch" in architecture.lower():
        executable_dir = toolsPath + '/arm'
    elif "x86" in architecture.lower():
        executable_dir = toolsPath + '/x86'
    else:
        executable_dir = toolsPath + '/x86'
    set_environment_variables(executable_dir)

    clean_data = False
    if args.configfile:
        data_dict = convert_json_file_into_dict(args.configfile)
        if 'cleanData' in data_dict:
            clean_data = data_dict['cleanData']
            data_dict.pop('cleanData')
        commands = generate_run_command_through_configfile(data_dict)
    else:
        commands = [generate_run_command(args, extra_args)]

    # if args.withdocker:
    #    run_with_docker(command, args)
    #    return

    shutil.rmtree(reports_path, ignore_errors=True)
    shutil.os.mkdir(reports_path)
    start_time = datetime.datetime.now()

    with open(LOG_FILE, 'w') as f:
        f.write(f'Starting time: {start_time}\n')
    f.close()

    suites_succeed = 0
    is_succeed = False
    for command in commands:
        log_file_size_bytes = os.path.getsize(LOG_FILE)
        log_file_size_bytes_max = 1024 * 1024 * 1024
        if log_file_size_bytes >= log_file_size_bytes_max:
            now_time = datetime.datetime.now()
            os.rename(reports_path + '/' + log_file_name,
                      reports_path + '/' + log_file_name + '.' + now_time.strftime('%Y-%m-%d-%H:%M:%S'))
        with open(LOG_FILE, 'a') as f:
            print(f'Running commands: ' + ' '.join(command))
            f.write(f'Running commands: ' + ' '.join(command) + '\n')
            with open(SUITE_RESULTS, 'wb+') as suiteResults:
                suiteResults.truncate()
                result = subprocess.run(command, stdout=suiteResults)
                if result.returncode == 0:
                    last_4_lines = tail(suiteResults, 4)
                    # just write summary to the final log if test suite run successfully
                    if test_if_suite_run_success(last_4_lines):
                        is_succeed = True
                        f.write('\n'.join(last_4_lines))
                        f.write("\n\n")
                    else: # write the whole file to the final log if failed to run testsuites
                        suiteResults.seek(0)
                        dump_failed_suite_log(suiteResults, f)
                        f.write("\n\n")
                else:
                    suiteResults.seek(0)
                    dump_failed_suite_log(suiteResults, f)
                    f.write("\n\n")

                suiteResults.seek(0)
                suiteResults.truncate()
                suiteResults.close()

                if is_succeed:
                    suites_succeed += 1
                    if clean_data:
                        dbpath_prefix = None
                        for item in command:
                            if '--dbpathPrefix=' in item:
                                dbpath_prefix = item.split('=')[1]
                                break
                        if dbpath_prefix is not None:
                            if os.path.exists(dbpath_prefix):
                                recursive_delete_except_logs(dbpath_prefix)
                        else:
                            print('dbpathPrefix is None')
        f.close()

    end_time = datetime.datetime.now()
    elapsed_time = end_time - start_time

    with open(LOG_FILE, 'a') as f:
        f.write(f'Summary:\n')
        f.write(f'  Start time: {start_time}\n')
        f.write(f'  End time: {end_time}\n')
        f.write(f'  Elapsed time: {elapsed_time}\n')
        f.write(f'  Total suites: {len(commands)}\n')
        f.write(f'  Succeed suites: {suites_succeed}\n')
        f.write(f'  Failed suites: {len(commands) - suites_succeed}\n')
    f.close()


def main():
    args, extra_args = parse_arguments()

    if args.command == 'list-suites':
        suites = list_suites()
        for suite in suites:
            print(suite)
    elif args.command == 'run':
        run(args, extra_args)


if __name__ == '__main__':
    main()
