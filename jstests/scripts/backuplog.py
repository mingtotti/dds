'''
执行备份脚本，host_list 指定主机列表，所有主机需具备相同的 user 和 passwd，
keep_file_list 指定需要备份的文件列表，backup_file 指定备份目录，
脚本会在 backup_file 目录下创建 host_list 中的主机名目录，然后将 keep_file_list 中的目录或文件备份到对应的主机目录下。
执行脚本需要预先安装 paramiko 库，使用 pip install paramiko 安装。
备份命令参考：
python backuplog.py -hl localhost -u root -p sequoiadb -k "/data/db/job*/resmoke/mongod.log*" "/data/db/job*/resmoke/*.stacktrace" "/data/ddstest/dds-test/engine/jstests/dds_js_test.log" -b /opt/backup/
'''
import os
import argparse
import paramiko
import concurrent.futures
import shlex


def backup_files(host_list, user, passwd, keep_file_list, backup_file):
    print("host_list: ", host_list)
    print("keep_file_list: ", keep_file_list)
    print("backup_file: ", backup_file)

    # 设置最大并发数
    max_concurrent = 5 if len(host_list) > 5 else len(host_list)

    # 使用ProcessPoolExecutor来实现多进程并发
    with concurrent.futures.ProcessPoolExecutor(max_workers=max_concurrent) as executor:

        # 在每个主机上执行备份
        future_to_host = {}
        for host in host_list:
            # 构建备份目录
            backup_dir = os.path.join(backup_file, host + "/")
            print("backup_dir: ", backup_dir)
            os.makedirs(backup_dir, exist_ok=True)

            port = 22
            future_to_host[executor.submit(scp_download, keep_file_list, backup_dir, host, port, user, passwd)] = host

        # 获取执行结果
        for future in concurrent.futures.as_completed(future_to_host):
            host = future_to_host[future]
            try:
                # 获取进程执行结果
                result = future.result()
                print(f"Download from host {host} completed successfully")
            except Exception as e:
                import traceback
                traceback.print_exc()
                print(f"Download from host {host} failed: {e}")


def scp_download(keep_file_list, backup_dir, hostname, port, username, password):
    # 创建 SFTP 连接
    transport = paramiko.Transport((hostname, port))
    transport.connect(username=username, password=password)
    sftp = paramiko.SFTPClient.from_transport(transport)

    # 创建 SSH 连接
    ssh = paramiko.SSHClient()
    ssh.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    ssh.connect(hostname, username=username, password=password)

    for keep_file in keep_file_list:
        keep_file_path = os.path.join(keep_file, keep_file)
        download_dir(ssh, sftp, keep_file_path, backup_dir)
    sftp.close()
    ssh.close()
    transport.close()


def download_dir(ssh, sftp, keep_file_path, backup_dir):
    keep_file_path_list = parse_directory(ssh, keep_file_path)
    for keep_file_path in keep_file_path_list:
        command = 'ls -d ' + keep_file_path
        stdin, stdout, stderr = ssh.exec_command(command)
        output_lines = stdout.readlines()
        for keep_file in output_lines:
            keep_file = keep_file.strip()
            backup_file_name = backup_dir + keep_file
            os.makedirs(os.path.dirname(backup_file_name), exist_ok=True)
            sftp.get(keep_file, backup_file_name)


def parse_directory(ssh, keep_file_path):
    # 将keep_file_path按/分割，逐级解析
    keep_file_path_list = keep_file_path.split('/')
    # 取出最后一个元素，然后删除最后一个元素
    keep_file = keep_file_path_list.pop()

    direcotry_list = ['']
    for item in keep_file_path_list:
        if item is not None and item != "":
            direcotry_list = [direcotry + "/" + item for direcotry in direcotry_list]
        if "*" in item:
            direcotry_list_copy = []
            for direcotry in direcotry_list:
                command = "ls -d " + direcotry
                stdin, stdout, stderr = ssh.exec_command(command)
                output_lines = stdout.readlines()
                for output_line in output_lines:
                    direcotry_list_copy.append(output_line.strip())
            direcotry_list = direcotry_list_copy[:]
    direcotry_list = [direcotry + "/" + keep_file for direcotry in direcotry_list]
    return direcotry_list


def parse_arguments():
    parser = argparse.ArgumentParser(description='Backup files from remote hosts.')
    parser.add_argument('-hl', '--host_list', nargs='+', help='List of host names')
    parser.add_argument('-u', '--user', required=True, help='User')
    parser.add_argument('-p', '--passwd', required=True, help='Password')
    parser.add_argument('-k', '--keep_file_list', nargs='+',
                        help='List of directories to backup (supporting regex), Use quotation marks for parameters')
    parser.add_argument('-b', '--backup_file', required=True, help='Backup destination directory')

    return parser.parse_args()


if __name__ == "__main__":
    args = parse_arguments()

    if args.host_list and args.keep_file_list and args.backup_file:
        backup_files(args.host_list, args.user, args.passwd, args.keep_file_list, args.backup_file)
    else:
        print("Missing required arguments. Use --help for help.")
