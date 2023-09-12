#!/bin/bash
####################################################################
# Decription: 
#    Start or stop service in install or upgrade sequoiadb-dds
####################################################################

EXEC_PATH=""
CTL_TOOL=""
DO_FORCE_STOP_SERVICE=0
DO_START_SERVICE=0
DO_STOP_SERVICE=0

function stopService()
{
   $CTL_TOOL stop --all > /dev/null 2>&1
   test $? -ne 0 && exit $?
}

function forceStopService()
{
   $CTL_TOOL stop --all --force > /dev/null 2>&1
   test $? -ne 0 && exit $?
}

function startService()
{
   $CTL_TOOL start --all > /dev/null 2>&1
   test $? -ne 0 && exit $?
}

main()
{
   ARGS=`getopt -o h --long path:,startService:,stopService:,forceStopService:: -n 'service_control.sh' -- "$@"`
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
         --forceStopService ) DO_FORCE_STOP_SERVICE=$2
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

   # InstallBuild will copy sdb_dds_ctl into /tmp directory,
   # make sure it have the right permission
   if [ "$EXEC_PATH" == "" ]; then
      exit 1
   fi
   CTL_TOOL="$EXEC_PATH/sdb_dds_ctl"
   chmod 0755 $CTL_TOOL

   if [ "$DO_START_SERVICE" == "true" ]; then
      startService
      exit 0
   fi
   
   if [ "$DO_FORCE_STOP_SERVICE" == "true" ]; then
      forceStopService
      exit 0
   fi
   
   if [ "$DO_STOP_SERVICE" == "true" ]; then
      stopService
      exit 0
   fi
}

main "$@"
