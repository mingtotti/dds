#!/bin/bash
####################################################################
# Decription: 
#    Start or stop service in install or upgrade sequoiadb-dds
####################################################################

EXEC_PATH=""
CTL_TOOL=""
FORCE_STOP=0
DEPLOY_VERSION=""
CONFIG_PATH=""
USER=""
DO_START_SERVICE=0
DO_STOP_SERVICE=0
DO_UPGRADE_SERVICE=0

CURRENT_DEPLOY_VERSION=""
CURRENT_DEPLOY_TAG=""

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

function exec_cmd()
{
    local cmd="${1}"
    su - "${USER}" -c "${cmd}"
    return $?
}

function load_deploy()
{
    local port=${1}
    local yaml="${CONFIG_PATH}/deploys/${port}.yaml"
    if [ ! -f "${yaml}" ]; then
        CURRENT_DEPLOY_VERSION=""
        CURRENT_DEPLOY_TAG=""
    else
        local deploy_version=`grep -E '^ *version *: *' ${yaml} | sed 's/ *version *: *//g'`
        CURRENT_DEPLOY_VERSION=${deploy_version}
        local deploy_tag=`grep -E '^ *tag *: *' ${yaml} | sed 's/ *tag *: *//g'`
        if [ "${deploy_tag}" == "" ]; then
            CURRENT_DEPLOY_TAG=""
        else
            CURRENT_DEPLOY_TAG="${deploy_tag}"
        fi
    fi
    return 0
}

function save_deploy()
{
    local port=${1}
    local deploy_version=${2}
    local deploy_tag=${3}
    local deploy_yaml="${CONFIG_PATH}/deploys/${port}.yaml"
    exec_cmd "touch ${deploy_yaml}"
    if [ $? -ne 0 ]; then
        echo "[ERROR] Failed to create file \"${deploy_yaml}\""
        return 1
    fi
    # file format
    # version: <version>
    exec_cmd "echo 'version: ${deploy_version}' > ${deploy_yaml}"
    if [ "${deploy_tag}" != "" ]; then
        exec_cmd "echo 'tag: "${deploy_tag}"' >> ${deploy_yaml}"
    fi
    return 0
}


function switch_one(){
    local port=${1}

    # load current version
    load_deploy ${port}
    test $? -ne 0 && echo "[ERROR] Failed to load deploy file for node \"${port}\"" && return 1

    # skip checking compatibility
    if [ "${CURRENT_DEPLOY_VERSION}" == "" ]; then
        save_deploy "${port}" "${DEPLOY_VERSION}" "${CURRENT_DEPLOY_TAG}"
        test $? -ne 0 && echo "[ERROR] Failed to save deploy file for node \"${port}\"" && return 1
        echo "[INFO] switch version for node \"${port}\" to ${DEPLOY_VERSION} successfully"
    fi

    return 0
}

function upgradeService()
{
    # switch all nodes
    local nodes=(`grep -rlE '^ *port *:.*' ${CONFIG_PATH}/local | awk -F '/' '{print $NF}' | grep -E '^[0-9]+\.yaml$'`)

    local fname
    for fname in "${nodes[@]}"
    do
        local port=`basename "${fname}" ".yaml"`
        switch_one ${port}
        test $? -ne 0 && echo "[WARNING] Failed to switch version for node \"${port}\"" >&2
    done
    return 0
}

main()
{
   ARGS=`getopt -o h --long path:,startService:,stopService:,upgradeService:,confPath:,user:,deployVersion:,force: -n 'service_control.sh' -- "$@"`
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
         --upgradeService )   DO_UPGRADE_SERVICE=$2
                              shift 2
                              ;;
         --force )            FORCE_STOP=$2
                              shift 2
                              ;;
         --confPath )         CONFIG_PATH=$2
                              shift 2
                              ;;
         --user )             USER=$2
                              shift 2
                              ;;
         --deployVersion )    DEPLOY_VERSION=$2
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

   if [ "$DO_UPGRADE_SERVICE" == "true" ]; then
      upgradeService
      exit 0
   fi
}

main "$@"
