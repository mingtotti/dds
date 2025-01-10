#!/bin/bash

required_max_version="3.0.2"

current_version=$(openssl version | awk '{print $2}'| sed 's/[a-zA-Z]*$//')

function compare_versions()
{
    IFS='.' read -r -a current <<< "$1"
    IFS='.' read -r -a required <<< "$2"

    for ((i=0; i<${#required[@]}; i++)); do
        current_value=${current[i]:-0}   
        required_value=${required[i]:-0}
        if ((current_value > required_value)); then
            return 1 
        elif ((current_value < required_value)); then
            return 2 
        fi
    done

    return 0
}

compare_versions "$current_version" "$required_max_version"
case $? in
    1)
        exit 1
        ;;
    2)
        exit 0
        ;;
    0)
        exit 0
        ;;
esac