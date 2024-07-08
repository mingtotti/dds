#!/bin/bash

if [ $# -ne 2 ]; then
  echo 1
  exit 0
fi

encoded_string=$1
K=$2
decoded_date=$(echo "$encoded_string" | openssl aes-128-cbc -d -k $K -base64 -pbkdf2 )
current_date=$(date +%Y%m%d)

if [[ ! $decoded_date =~ ^[0-9]{8}$ ]]; then
  echo 1
  exit 0
fi

if [[ "$decoded_date" > "$current_date" ]]; then
  echo 0
else
  echo 1
fi

exit 0