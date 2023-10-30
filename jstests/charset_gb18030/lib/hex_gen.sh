#!bin/sh
hexdump -v -e '/1 "%02x "' $1 | sed 's/0a /0a\n/g' > $2
