SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
export LD_LIBRARY_PATH=${LD_LIBRARY_PATH}:${SCRIPT_DIR}/../lib:${SCRIPT_DIR}

./dce_decoder exanic0
