#!/usr/bin/env bash
# Compila la versión release y arma el paquete portable con install.sh.
set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

command -v wx-config >/dev/null 2>&1 || { echo "Error: wx-config no está en el PATH" >&2; exit 1; }

VERSION="$(tr -d '\r\n' < packaging/VERSION)"
DIST_DIR="$PROJECT_ROOT/dist"
STAGE="$DIST_DIR/HotelManager-$VERSION"
TARBALL="$DIST_DIR/HotelManager-$VERSION.tar.gz"

[[ -f "$DIST_DIR/README.txt" ]] || { echo "Error: falta dist/README.txt" >&2; exit 1; }

echo "Compilando release $VERSION..."
rm -rf "$STAGE"
mkdir -p "$STAGE/bin" "$STAGE/doc" "$STAGE/lib"

g++ -std=c++14 -O2 $(wx-config --cppflags) -Wno-unused-local-typedefs \
	Application.cpp Fecha.cpp FechaHora.cpp GestorHotel.cpp \
	Habitacion.cpp HabitacionCompartida.cpp HabitacionSuite.cpp \
	OptimizadorReservas.cpp Reserva.cpp Sesion.cpp Simulador.cpp \
	WinExample.cpp WinHotel.cpp WinPrincipal.cpp wxfb_project.cpp \
	-o "$STAGE/bin/HotelManager.bin" $(wx-config --libs)

strip "$STAGE/bin/HotelManager.bin"
(cd "$STAGE" && sha256sum "bin/HotelManager.bin" > "bin/HotelManager.bin.sha256")

cp -f docs/*.txt "$STAGE/doc/"
cp -f "$DIST_DIR/README.txt" "$STAGE/README.txt"
cp -f packaging/VERSION "$STAGE/VERSION"
cp -f packaging/install.sh packaging/uninstall.sh packaging/run.sh "$STAGE/"
chmod +x "$STAGE/install.sh" "$STAGE/uninstall.sh" "$STAGE/run.sh"

# Mantener actualizado el binario que ya estaba en dist/.
cp -f "$STAGE/bin/HotelManager.bin" "$DIST_DIR/HotelManager.bin"
chmod +x "$DIST_DIR/HotelManager.bin"

rm -f "$TARBALL"
tar -czf "$TARBALL" -C "$DIST_DIR" "HotelManager-$VERSION"

echo
echo "Paquete:   $TARBALL"
echo "Binario:   $DIST_DIR/HotelManager.bin"
echo
echo "Instalar:"
echo "  tar -xzf $(basename "$TARBALL")"
echo "  cd HotelManager-$VERSION"
echo "  ./install.sh"
