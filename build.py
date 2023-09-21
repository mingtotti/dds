import sys
import subprocess
from datetime import datetime
from env import DDS_VERSION

def generate_version_file(argv):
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
        file.write('SequoiaDB(DDS) version: {}\n'.format(DDS_VERSION))
        file.write('Release: {}\n'.format(git_release))
        file.write('Git version: {}\n'.format(git_version))
        # generate compile type
        if "--dbg" in argv:
            last_string = time_string + '(Debug)'
        else:
            last_string = time_string
        file.write(last_string + '\n')



def main():
    generate_version_file(sys.argv)
    build_process = subprocess.run("python3 buildscripts/scons.py --variables-files=env.py --disable-warnings-as-errors " + " ".join(sys.argv[1:]), shell=True )
    if build_process.returncode:
        sys.exit(build_process.returncode)

if __name__ == '__main__':
    main()
