#!/bin/bash
set -e

RUTA_SOCKET="/var/lib/sentinel/sentinel.sock"

echo "$@" | socat -t 30000 - UNIX-CONNECT:"$RUTA_SOCKET"