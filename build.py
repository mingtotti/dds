import sys
import subprocess
from datetime import datetime
import re

def generate_version_file(argv, dds_version):
    def extract_basic_dds_version(version_string):
        # match like '3.4' or '3.4.2' in version string 
        pattern = r'\d+\.\d+(\.\d+)?'
        match = re.search(pattern, version_string)
        if match:
            return match.group(0)
        else:
            print("Invalid dds version: {}".format(version_string))
            sys.exit(1)

    # get git version
    git_version_res = subprocess.run('git rev-parse HEAD', stdout=subprocess.PIPE, stderr=subprocess.PIPE, shell=True)
    if 0 == git_version_res.returncode:
        git_version = git_version_res.stdout.strip().decode('utf-8')
        if git_version is None:
            print("Get git version failed")
            sys.exit(1)
    else:
        print("Get git version failed")
        sys.exit(1)

    # get git release
    git_release_res = subprocess.run("git rev-list --all | awk -v git_head=`git show-ref --head --hash HEAD | head -n1` '$0==git_head {i=1;next};i' | wc -l",
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE, shell=True)
    if 0 == git_release_res.returncode:
        git_release = git_release_res.stdout.strip().decode('utf-8')
        if git_release is None:
            print("Get git release failed")
            sys.exit(1)
    else:
        print("Get git release failed")
        sys.exit(1)
    
    # generate build time
    current_time = datetime.now()
    time_string = current_time.strftime("%Y-%m-%d-%H:%M:%S")

    # generate version file
    with open('VERSION', 'w') as file:
        file.write('SequoiaDB(DDS) version: {}\n'.format(extract_basic_dds_version(dds_version)))
        file.write('Release: {}\n'.format(git_release))
        file.write('Git version: {}\n'.format(git_version))
        # generate compile type
        if "--dbg" in argv:
            last_string = time_string + '(Debug)'
        else:
            last_string = time_string
        file.write(last_string + '\n')

def get_dds_version(argv):
    temp = list(filter(lambda arg: "DDS_VERSION" in arg, argv))
    if len(temp) > 0:
        return temp[-1][len("DDS_VERSION="):]

    try:
        out_bytes = subprocess.check_output(["git", "describe", "--abbrev=7"], stderr=subprocess.STDOUT)
        dds_version = out_bytes.decode("utf-8").strip()
        return dds_version[1:]
    except subprocess.CalledProcessError as e:
        out_bytes = e.output
        print(out_bytes.decode("utf-8").strip())
        print("Please add a conforming DDS_VERSION=x.y.z[-extra] as an argument.")
        sys.exit(e.returncode)

def main():
    dds_version = get_dds_version(sys.argv)
    generate_version_file(sys.argv, dds_version)
    build_process = subprocess.run("python3 buildscripts/scons.py --variables-files=etc/scons/mongodbtoolchain_v3_gcc.vars --variables-files=env.py --disable-warnings-as-errors " + f"DDS_VERSION={dds_version} " + " ".join(sys.argv[1:]), shell=True )
    if build_process.returncode:
        sys.exit(build_process.returncode)

if __name__ == '__main__':
    main()
