#!/usr/bin/env bash
# Desinstala HotelManager. Por defecto conserva los archivos .dat.
set -euo pipefail

PREFIX="${PREFIX:-$HOME/.local}"
APPDIR="$PREFIX/share/HotelManager"
PURGE=0

usage() {
	cat <<EOF
Uso: $0 [--purge]

  --purge   Borra también los datos en $APPDIR/data.
EOF
}

for arg in "$@"; do
	case "$arg" in
		--purge) PURGE=1 ;;
		-h|--help) usage; exit 0 ;;
		*) echo "Opción desconocida: $arg" >&2; usage >&2; exit 1 ;;
	esac
done

rm -f "$PREFIX/bin/hotelmanager"
rm -f "$PREFIX/share/applications/hotelmanager.desktop"
rm -rf "$APPDIR/bin" "$APPDIR/lib" "$APPDIR/share" \
       "$APPDIR/README.txt" "$APPDIR/VERSION"

if [[ "$PURGE" -eq 1 ]]; then
	rm -rf "$APPDIR"
	echo "HotelManager desinstalado; datos eliminados."
else
	rmdir "$APPDIR" 2>/dev/null || true
	echo "HotelManager desinstalado; los datos se conservan en $APPDIR/data."
fi
