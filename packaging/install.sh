#!/usr/bin/env bash
# Instalación de HotelManager en el directorio del usuario (sin sudo).
set -euo pipefail

PACKAGE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PREFIX="${PREFIX:-$HOME/.local}"
APPDIR="$PREFIX/share/HotelManager"
BINDIR="$PREFIX/bin"
DESKTOPDIR="$PREFIX/share/applications"
DATADIR="${HOTELMANAGER_DATA_DIR:-$APPDIR/data}"

die() {
	echo "Error: $*" >&2
	exit 1
}

[[ -x "$PACKAGE_DIR/bin/HotelManager.bin" ]] || \
	die "no se encontró $PACKAGE_DIR/bin/HotelManager.bin"

mkdir -p "$APPDIR/bin" "$APPDIR/lib" "$APPDIR/share/doc" \
         "$DATADIR" "$BINDIR" "$DESKTOPDIR"

cp -f "$PACKAGE_DIR/bin/HotelManager.bin" "$APPDIR/bin/HotelManager.bin"
chmod +x "$APPDIR/bin/HotelManager.bin"

if [[ -f "$PACKAGE_DIR/README.txt" ]]; then
	cp -f "$PACKAGE_DIR/README.txt" "$APPDIR/README.txt"
fi
if [[ -f "$PACKAGE_DIR/VERSION" ]]; then
	cp -f "$PACKAGE_DIR/VERSION" "$APPDIR/VERSION"
fi
if [[ -d "$PACKAGE_DIR/doc" ]]; then
	cp -a "$PACKAGE_DIR/doc/." "$APPDIR/share/doc/"
fi
if [[ -d "$PACKAGE_DIR/lib" ]]; then
	cp -a "$PACKAGE_DIR/lib/." "$APPDIR/lib/"
fi

# Lanzador generado con las rutas ya resueltas. Los datos se guardan en
# $APPDIR/data (o en HOTELMANAGER_DATA_DIR si se define en el entorno).
printf -v APPDIR_Q '%q' "$APPDIR"
printf -v DATADIR_Q '%q' "$DATADIR"
printf -v BIN_Q '%q' "$APPDIR/bin/HotelManager.bin"

cat > "$BINDIR/hotelmanager" <<EOF
#!/usr/bin/env bash
set -euo pipefail
APPDIR=$APPDIR_Q
DATA_DIR=\${HOTELMANAGER_DATA_DIR:-$DATADIR_Q}
mkdir -p "\$DATA_DIR"
export LD_LIBRARY_PATH="\$APPDIR/lib:\${LD_LIBRARY_PATH:-}"
cd "\$DATA_DIR"
exec $BIN_Q "\$@"
EOF
chmod +x "$BINDIR/hotelmanager"

cat > "$DESKTOPDIR/hotelmanager.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=HotelManager
Comment=Gestión hotelera
Exec="$BINDIR/hotelmanager"
Icon=hotelmanager
Terminal=false
Categories=Office;
EOF

echo "HotelManager instalado en: $APPDIR"
echo "Comando:                   $BINDIR/hotelmanager"
echo "Datos persistentes en:     $DATADIR"

if [[ ":$PATH:" != *":$BINDIR:"* ]]; then
	echo
	echo "Para ejecutarlo como 'hotelmanager', agregá $BINDIR al PATH:"
	echo "  echo 'export PATH=\"\$HOME/.local/bin:\$PATH\"' >> ~/.bashrc"
fi
