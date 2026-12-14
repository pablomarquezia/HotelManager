#!/usr/bin/env bash
# Lanzamiento portable desde la carpeta descomprimida del paquete.
set -euo pipefail

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DATA_DIR="${HOTELMANAGER_DATA_DIR:-$DIR/data}"

mkdir -p "$DATA_DIR"
export LD_LIBRARY_PATH="$DIR/lib:${LD_LIBRARY_PATH:-}"

cd "$DATA_DIR"
exec "$DIR/bin/HotelManager.bin" "$@"
