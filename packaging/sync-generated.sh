#!/usr/bin/env bash
#wxFormBuilder genera .h y .cpp juntos. Este script deja el header en include/
# y el fuente en source/ después de regenerar la interfaz.
set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

movido=0

for ruta in wxfb_project.h source/wxfb_project.h; do
	if [[ -f "$ruta" ]]; then
		if [[ "$ruta" != "include/wxfb_project.h" ]]; then
			mv -f "$ruta" include/wxfb_project.h
			movido=1
		fi
	fi
done

if [[ -f wxfb_project.cpp ]]; then
	mv -f wxfb_project.cpp source/wxfb_project.cpp
	movido=1
fi

if [[ "$movido" -eq 1 ]]; then
	echo "Archivos generados por wxFormBuilder sincronizados: include/wxfb_project.h, source/wxfb_project.cpp"
fi
