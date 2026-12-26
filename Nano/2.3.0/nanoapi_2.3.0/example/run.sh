#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
BIN_DIR="${SCRIPT_DIR}/bin"
API_BIN_DIR=$(cd "${SCRIPT_DIR}/../linux.x64" && pwd)
CONFIG_FILE="${SCRIPT_DIR}/HSNanoConfig.ini"
ENV_FILE="${SCRIPT_DIR}/account.env"

usage() {
    echo "用法: ./run.sh <01|02|03|04>"
    echo "  01  登录与查询（只读）"
    echo "  02  真实报单并尝试撤单（可能成交，请用模拟环境）"
    echo "  03  断线恢复与实例重建（只读常驻）"
    echo "  04  单合约策略骨架（默认不报单，就绪后对所有已报回报尝试撤单）"
}

case "${1:-}" in
    01) TARGET_NAME="01_connect_and_query" ;;
    02) TARGET_NAME="02_order_and_cancel" ;;
    03) TARGET_NAME="03_recovery" ;;
    04) TARGET_NAME="04_strategy" ;;
    *)
        usage
        exit 1
        ;;
esac

if [ ! -f "${CONFIG_FILE}" ]; then
    echo "[错误] 未找到配置文件: ${CONFIG_FILE}"
    exit 1
fi

if [ ! -f "${ENV_FILE}" ]; then
    echo "[错误] 未找到账号配置文件: ${ENV_FILE}"
    exit 1
fi

# 加载账号参数
# shellcheck disable=SC1090
source "${ENV_FILE}"

# 启动前防呆检查：提醒新手替换占位符
for var_name in ACCOUNT_ID PASSWORD APP_ID AUTH_CODE INSTRUMENT_ID; do
    val="${!var_name}"
    if [ -z "${val}" ] || [[ "${val}" == 请填写* ]]; then
        echo "[提示] 请先编辑 ${ENV_FILE}，填写真实的 ${var_name} 后再运行。"
        exit 1
    fi
done

TARGET_BIN="${BIN_DIR}/${TARGET_NAME}"
if [ ! -x "${TARGET_BIN}" ]; then
    echo "[提示] 未找到可执行文件 ${TARGET_BIN}，请先在当前目录执行: make"
    exit 1
fi

if [ ! -f "${API_BIN_DIR}/hsnanoapi.so" ]; then
    echo "[错误] 未找到动态库 ${API_BIN_DIR}/hsnanoapi.so"
    exit 1
fi

mkdir -p "${SCRIPT_DIR}/log"
export LD_LIBRARY_PATH="${API_BIN_DIR}:${LD_LIBRARY_PATH}"
# 确保 Solarflare 网卡检测工具 ethtool 可见
export PATH="/sbin:/usr/sbin:${PATH}"

cd "${SCRIPT_DIR}"
exec "${TARGET_BIN}" \
    "${CONFIG_FILE}" \
    "${ACCOUNT_ID}" \
    "${PASSWORD}" \
    "${BIND_SESSION_ID}" \
    "${APP_ID}" \
    "${AUTH_CODE}" \
    "${INSTRUMENT_ID}"
