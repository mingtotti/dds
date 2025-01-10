#coding=utf-8

import os
import sys
import argparse
import glob
import platform
import subprocess
import shutil
import tarfile
import re

CPU_ARCH = platform.machine()
ROOT_PATH = os.path.abspath(os.path.dirname(__file__))
DEFAULT_OUTPUT_PATH = os.path.join(ROOT_PATH, 'output')
LOG_FILE = None
DDS_VERSION = None


# options parse
class OptionsMgr:
    def __init__(self):
        self.__parser = argparse.ArgumentParser()
        build_group = self.__parser.add_argument_group('build arguments')
        build_group.add_argument(
            '--output-path', type = str, default=DEFAULT_OUTPUT_PATH,
            help = 'Output Path'
        )

        build_group.add_argument(
            '--tools-path', type = str,
            help = 'Archive Tools Path'
        )

        build_group.add_argument(
            '--cc-path', type = str,
            help = 'Cluster Configuration Tool Path'
        )

        build_group.add_argument(
            '--pack-dbg', action='store_true',
            help = 'Pack DDS Debug Infomation'
        )

        build_group.add_argument(
            '--log', type = str,
            help = 'Package Log File'
        )

        build_group.add_argument(
            '--pigz', action='store_true',
            help = 'Enable pigz for rapid compression.(Need to install pigz first)'
        )

        build_group.add_argument(
            '--poc', action='store_true',
            help = 'Pack POC-related content '
        )

    def parse_args(self):
        self.args = self.__parser.parse_args()

    def get_output_path(self):
        return self.args.output_path

    def get_tools_path(self):
        return self.args.tools_path

    def get_cc_path(self):
        return self.args.cc_path

    def need_pack_dbg(self):
        return self.args.pack_dbg

    def get_log(self):
        return self.args.log

    def get_pigz(self):
        return self.args.pigz

    def get_poc(self):
        return self.args.poc

def init_log(log_file):
    global LOG_FILE
    LOG_FILE = log_file
    # remove the old log file
    if LOG_FILE is not None and os.path.exists(LOG_FILE):
        os.remove(LOG_FILE)

def print_log(log_content):
    if LOG_FILE:
        with open(LOG_FILE, 'a', encoding='utf-8') as log_file:
            log_file.write(log_content)
            log_file.write('\n')
            log_file.flush()
    else:
        print(log_content)

def err_exit(rs, err_msg):
    if rs != 0:
        print_log('Return code: {}'.format(rs))
        print_log(err_msg)
        sys.exit(1)

def run_command(cmd):
    print_log('Run command: {}'.format(cmd))
    cmdRes = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, shell=True)
    if 0 == cmdRes.returncode:
        print_log(cmdRes.stdout.decode('utf-8'))
    else:
        print_log(cmdRes.stderr.decode('utf-8'))
        err_msg = 'Run command {} failed'.format(cmd)
        err_exit(cmdRes.returncode, err_msg)

def copy_file(src, target):
    files = glob.glob(src)
    for file in files:
        cmd = 'cp -r {} {}'.format(file, target)
        run_command(cmd)

def remove_file(src):
   if os.path.exists(src):
      print_log('Remove file {}'.format(src))
      if os.path.isdir(src):
         shutil.rmtree(src)
      else:
         os.remove(src)

def chmod(src, privilege):
    files = glob.glob(src)
    for file in files:
        cmd = 'chmod {} {}'.format(privilege, file)
        run_command(cmd)

def find_and_copy_libs(opt_mgr):
    binary_file_path = os.path.join(ROOT_PATH, "build/install/bin/mongod")
    lib_output_path = os.path.join(opt_mgr.get_output_path(), 'sequoiadb-dds/lib')
    res = subprocess.run(['ldd', binary_file_path], stdout=subprocess.PIPE, stderr=subprocess.PIPE)

    if 0 == res.returncode:
        libs = {}
        lines = res.stdout.decode('utf-8').split('\n')
        for line in lines:
            parts = line.split()
            if len(parts) == 4 and parts[1] == "=>":
                lib_name = parts[0]
                lib_path = parts[2]
                libs[lib_name] = lib_path

        libssl_path = libs.get('libssl.so.3')
        libcrypto_path = libs.get('libcrypto.so.3')
        if not libssl_path or not libcrypto_path:
            err_exit(1, 'Shared library does not exist')

        copy_file(libssl_path, lib_output_path)
        copy_file(libcrypto_path, lib_output_path)
    else:
        err_exit(res.returncode, 'Run command ldd failed')

def extract_and_copy_tools(opt_mgr):
    print_log('Start extracting archive tools')
    if CPU_ARCH == 'x86_64':
        archive_tools_path = os.path.join(opt_mgr.get_tools_path(), 'dds-tools-linux_x86_64.tar.gz')
    elif CPU_ARCH == 'aarch64':
        archive_tools_path = os.path.join(opt_mgr.get_tools_path(), 'dds-tools-linux_aarch64.tar.gz')
    else:
        archive_tools_path = None

    if archive_tools_path and os.path.exists(archive_tools_path):
        archive_output_path = os.path.join(opt_mgr.get_output_path(), 'sequoiadb-dds/bin')
        with tarfile.open(archive_tools_path, 'r:gz') as tar:
            tar.extractall(opt_mgr.get_output_path())
        if CPU_ARCH == 'x86_64':
            copy_file(os.path.join(opt_mgr.get_output_path(), 'dds-tools-linux_x86_64/*'), archive_output_path)
        elif CPU_ARCH == 'aarch64':
            copy_file(os.path.join(opt_mgr.get_output_path(), 'dds-tools-linux_aarch64/*'), archive_output_path)
    else:
        err_exit(1, 'Archive tools does not exist')

    print_log('Finish extracting archive tools')

def check_env(opt_mgr):
    global GIT_VERSION, DDS_VERSION, GIT_RELEASE
    run_command('python3 --version')
    run_command('ldd --version')
    run_command('build/install/bin/mongo --version')
    if (opt_mgr.get_pigz()):
        run_command('pigz --version')
    if (opt_mgr.get_poc()):
        run_command('gzexe --version')
    os.umask(0o022)

    # get dds version
    with open('VERSION', 'r') as file:
        for line in file:
            if 'SequoiaDB(DDS) version:' in line:
                DDS_VERSION = line.split('SequoiaDB(DDS) version:')[1].strip()
                print_log('DDS Version: {}'.format(DDS_VERSION))
                break
    if DDS_VERSION is None:
        err_exit(1, "Get DDS Version failed")

def pack_dds(opt_mgr):
    print_log("Start packing dds")

    # init output env
    dds_path = os.path.join(opt_mgr.get_output_path(), 'sequoiadb-dds')
    remove_file(dds_path)
    os.makedirs(dds_path, mode=0o755)

    dirs = ['bin', 'conf/local', 'conf/guard', 'conf/limits', 'conf/deploys',
            'conf/locks', 'lib', 'script', 'licenses']
    for dir in dirs:
        os.makedirs(os.path.join(dds_path, dir), mode=0o755)

    bin_path = os.path.join(dds_path, 'bin')

    # copy the specified files to the bin directory
    files_need_copy = ['mongod', 'mongos', 'mongo']
    src_bin_path = os.path.join(ROOT_PATH, "build/install/bin")
    files_in_directory = os.listdir(src_bin_path)
    for file in files_in_directory:
        if file in files_need_copy:
            copy_file(os.path.join(src_bin_path, file), bin_path)

    # copy archive tools
    if opt_mgr.get_tools_path():
        extract_and_copy_tools(opt_mgr)

    # copy libs
    find_and_copy_libs(opt_mgr)

    # copy license file
    copy_file(os.path.join(ROOT_PATH, 'licenses/license_en.txt'), os.path.join(dds_path, 'licenses'))

    # copy version file
    copy_file(os.path.join(ROOT_PATH, 'VERSION'), dds_path)

    # copy the specified files to the script directory
    script_path = os.path.join(dds_path, 'script')
    script_files_need_copy = ['compatible.sh', 'service_control.sh', 'version.conf', 'set_env.sh', 'openssl_version_check.sh']
    src_srcipt_path = os.path.join(ROOT_PATH, "script")
    files_in_directory = os.listdir(src_srcipt_path)
    for file in files_in_directory:
        if file in script_files_need_copy:
            copy_file(os.path.join(src_srcipt_path, file), script_path)

    # copy ctl tools
    copy_file(os.path.join(src_srcipt_path, "sdb_dds_ctl"), bin_path)
    copy_file(os.path.join(src_srcipt_path, "sequoiadb-dds-guard.service"), script_path)
    copy_file(os.path.join(src_srcipt_path, "sequoiadb-dds-guard"), script_path)
    copy_file(os.path.join(src_srcipt_path, "99-sequoiadb-dds-limits.conf"), script_path)
    copy_file(os.path.join(src_srcipt_path, "sequoiadb-dds-cron"), script_path)

    # copy ICU dir
    src_ICU_path = os.path.join(ROOT_PATH, 'src/third_party/icu4c-57.1/dict')
    copy_file(src_ICU_path, dds_path)

    # copt poc file
    if opt_mgr.get_poc():
        copy_file(os.path.join(src_srcipt_path, "product_key_check.sh"), script_path)
        poc_file_path = os.path.join(script_path, "product_key_check.sh")
        run_command('gzexe {}'.format(poc_file_path))
        remove_file(poc_file_path+'~')
        run_command('mv {} {}'.format(poc_file_path, os.path.join(script_path, "c2RiZGRz.sh")))

    # change file mode
    chmod(os.path.join(dds_path, 'VERSION'), '0644')
    chmod(os.path.join(bin_path, '*'), '0755')
    chmod(os.path.join(script_path, '*.sh'), '0755')
    chmod(os.path.join(script_path, 'version.conf'), '0644')
    chmod(os.path.join(script_path, 'sequoiadb-dds-guard.service'), '0644')
    chmod(os.path.join(script_path, 'sequoiadb-dds-guard'), '0755')
    chmod(os.path.join(script_path, '99-sequoiadb-dds-limits.conf'), '0644')
    chmod(os.path.join(script_path, 'sequoiadb-dds-cron'), '0644')
    chmod(os.path.join(dds_path, 'licenses/*'), '0644')
    chmod(os.path.join(dds_path, 'lib/*'), '0755')
    # change ICU files mode
    ICU_dict_path = os.path.join(dds_path, "dict")
    for root, dirs, files in os.walk(ICU_dict_path):
        for file in files:
            file_path = os.path.join(root, file)
            os.chmod(file_path, 0o644)

    # create lock file
    lock_file = os.path.join(dds_path, 'conf', 'locks', 'sdb_dds_ctl.lock')
    open(lock_file, 'w').close()
    chmod(lock_file, '0644')

    # make tar file
    print_log("Start making dds tar file")
    tar_file = os.path.join(opt_mgr.get_output_path(), 'sequoiadb-dds.tar.gz')
    if (opt_mgr.get_pigz()):
        run_command('tar --use-compress-program=pigz -cf {} -C {} {}'
                    .format(tar_file, os.path.dirname(dds_path), os.path.basename(dds_path)))
    else:
        with tarfile.open(tar_file, 'w:gz') as tar:
            tar.add(dds_path, arcname = os.path.basename(dds_path))
    print_log("Finish making dds tar file")

    print_log("Finish packing dds")

def pack_dds_dbginfo(opt_mgr):
    print_log("Start packing debug info")

    # init output env
    file_name = 'sequoiadb-dds-dbginfo-{}-linux_{}'.format(DDS_VERSION, CPU_ARCH)
    dbg_path = os.path.join(opt_mgr.get_output_path(), file_name)
    remove_file(dbg_path)
    os.makedirs(dbg_path, mode=0o755)

    # find debug info files
    debug_files = ['mongod.debug', 'mongos.debug', 'mongo.debug']
    found_files = []
    find_path = os.path.join(ROOT_PATH, 'build')
    for root, _, files in os.walk(find_path):
        for file in debug_files:
            if file in files:
                found_file_path = os.path.join(root, file)
                found_files.append(found_file_path)

    if len(found_files) != len(debug_files):
        err_exit(1, "Not all debug info files were found")

    # copy all debug info files
    for file_path in found_files:
        copy_file(file_path, dbg_path)

    # change file mode
    chmod(os.path.join(dbg_path, '*.debug'), '0755')

    # make tar file
    print_log("Start making debug info tar file")
    tar_name = file_name + '.tar.gz'
    tar_file = os.path.join(opt_mgr.get_output_path(), tar_name)
    if (opt_mgr.get_pigz()):
        run_command('tar --use-compress-program=pigz -cf {} -C {} {}'
                    .format(tar_file, os.path.dirname(dbg_path), os.path.basename(dbg_path)))
    else:
        with tarfile.open(tar_file, 'w:gz') as tar:
            tar.add(dbg_path, arcname = file_name)
    print_log("Finish making debug info tar file")

    print_log("Finish packing debug info")


def main():
    opt_mgr = OptionsMgr()
    opt_mgr.parse_args()
    init_log(opt_mgr.get_log())
    check_env(opt_mgr)
    if not os.path.exists(opt_mgr.get_output_path()):
        os.makedirs(opt_mgr.get_output_path(), mode=0o755)
    pack_dds(opt_mgr)

    if opt_mgr.need_pack_dbg():
        pack_dds_dbginfo(opt_mgr)

if __name__ == "__main__":
    sys.exit(main())
