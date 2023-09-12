#!/bin/bash
####################################################################
# Decription: 
#    Start or stop service in install or upgrade sequoiadb-dds
####################################################################

EXEC_PATH=""
CTL_TOOL=""
FORCE_STOP=0
DO_START_SERVICE=0
DO_STOP_SERVICE=0

function stopService()
{
   # CI packaging framework may return 1/0 or true/false
   if [ "$FORCE_STOP" == "1" ] || [ "$FORCE_STOP" == "true" ]; then
      $CTL_TOOL stop --all --force > /dev/null 2>&1
   else
      $CTL_TOOL stop --all > /dev/null 2>&1
   fi
   test $? -ne 0 && exit $?
}

function startService()
{
   $CTL_TOOL start --all > /dev/null 2>&1
   test $? -ne 0 && exit $?
}

main()
{
   ARGS=`getopt -o h --long path:,startService:,stopService:,force: -n 'service_control.sh' -- "$@"`
   ret=$?
   test $ret -ne 0 && return $ret
   eval set -- "${ARGS}"

   while true
   do
      case "$1" in
         --path )             EXEC_PATH=$2
                              shift 2
                              ;;
         --startService )     DO_START_SERVICE=$2
                              shift 2
                              ;;
         --stopService )      DO_STOP_SERVICE=$2
                              shift 2
                              ;;
         --force )            FORCE_STOP=$2
                              shift 2
                              ;;
         -- )                 shift
                              break
                              ;;
         * )                  echo "Invalid parameters: $1"
                              return 1
                              ;;
      esac
   done

   if [ "$EXEC_PATH" == "" ]; then
      exit 1
   fi
   CTL_TOOL="$EXEC_PATH/sdb_dds_ctl"

   if [ "$DO_START_SERVICE" == "true" ]; then
      startService
      exit 0
   fi
   
   if [ "$DO_STOP_SERVICE" == "true" ]; then
      stopService
      exit 0
   fi
}

main "$@"
