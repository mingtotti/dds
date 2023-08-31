import sys
import subprocess

def main():
    subprocess.run("python3 buildscripts/scons.py --variables-files=env.py --disable-warnings-as-errors " + " ".join(sys.argv[1:]), shell=True )

if __name__ == '__main__':
    main()