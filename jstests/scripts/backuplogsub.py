# -- coding: utf-8 --
'''
调用backuplog.py中的backup_files，传递父目录，自行依据type类型组装keep_file_list
'''
import argparse
import json
from backuplog import backup_files


def run_backup_log(args):
    config_file_path = args.configfile
    with open(config_file_path, 'r') as file:
        data = json.load(file)

        # convert json file into dict
        if isinstance(data, dict):
            data_dict = data


    host_list = data_dict['host_list']
    user = data_dict['user']
    passwd = data_dict['passwd']
    backup_file = data_dict['backup_file']
    type = data_dict['type']
    keep_file_list = ''
    if type == 'dds-jstest':
        dbpath = data_dict['dbpath']
        ddstest_path = data_dict['ddstest_path']
        keep_file_list = get_dds_jstest_keep_file_list(dbpath, ddstest_path)

    backup_files(host_list, user, passwd, keep_file_list, backup_file)


def get_dds_jstest_keep_file_list(dbpath, ddstest_path):
    # 需要备份的对应子目录
    dbpath_sub_list = ['*/job*/*/*.log', '*/job*/*/*/*.log']
    ddstest_path_sub_list = ['reports/dds_js_test.log*']
    keep_file_list = []
    for dbpath_sub in dbpath_sub_list:
        keep_file_list.append(dbpath + "/" + dbpath_sub)
    for ddstest_path_sub in ddstest_path_sub_list:
        keep_file_list.append(ddstest_path + "/" + ddstest_path_sub)
    return keep_file_list


def parse_arguments():
    parser = argparse.ArgumentParser(description='Backup files from remote hosts.')
    parser.add_argument('--configfile', type=str,
                            help='Specify JSON format backup configuration file, and refer to ddsjstestconf.json for specified parameters')

    return parser.parse_args()


if __name__ == "__main__":
    args = parse_arguments()

    run_backup_log(args)
