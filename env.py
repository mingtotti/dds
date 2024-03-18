import os

RPATH="\\$$$$\\$$$$ORIGIN/../lib"
MONGO_VERSION="6.0.12"
ENV={
    "PATH": os.environ["PATH"]
}
LINKFLAGS="-static-libstdc++"
LIBS="stdc++fs"
