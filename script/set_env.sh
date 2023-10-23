#!/bin/bash
####################################################################
# Decription: 
#    1. Set ICU environment variable
####################################################################

function add_environment_variable()
{
   local variable_name="$1"
   local variable_value="$2"
   echo "export $variable_name=\"$variable_value\"" >> "$bashrc_path"
   test $? -ne 0 && exit $?
}

function remove_environment_variable()
{
   local variable_name="$1"
   sed -i "/export $variable_name=/d" "$bashrc_path"
   test $? -ne 0 && exit $?
}

function override_environment_variable()
{
   local variable_name="$1"
   local variable_value="$2"
   remove_environment_variable $variable_name
   add_environment_variable $variable_name $variable_value
}

function set_ICU_DATA()
{
   local ICU_VAR_NAME="ICU_DATA"
   local ICU_PATH="$path/dict/icudt73l"

   if [ "$action" = "add" ]; then
      override_environment_variable $ICU_VAR_NAME $ICU_PATH
   elif [ "$action" = "remove" ]; then
      remove_environment_variable $ICU_VAR_NAME
   fi
}

function main()
{
   if [ "$#" -ne 3 ]; then
      echo "Usage: $0 <action> <install username> <install path>"
      exit 1
   fi

   action="$1"
   username="$2"
   tmppath="$3"
   path="${tmppath%/}"

   if [ "$action" != "add" ] && [ "$action" != "remove" ]; then
      echo "Error: Action must be 'add' or 'remove'."
      exit 1
   fi
   
   if id "$username" &>/dev/null; then
      local home_path=$(eval echo ~$username)
      bashrc_path="$home_path/.bashrc"
   else
      echo "Error: User $username does not exist."
      exit 1
   fi

   set_ICU_DATA
   exit 0
}

main "$@"


   