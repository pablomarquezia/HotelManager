# Packaging de HotelManager

Esta carpeta contiene los scripts para generar un paquete portable y para
instalarlo en el directorio del usuario, sin `sudo`.

## Generar el paquete

Desde la raíz del repositorio:

```bash
./packaging/build-package.sh
```

El script compila la configuración release (C++14, `-O2`, binario `strip`),
actualiza `dist/HotelManager.bin` y genera:

```text
dist/HotelManager-<VERSION>.tar.gz
```

La versión se toma de `packaging/VERSION`.

## Contenido del paquete

```text
HotelManager-<VERSION>/
  bin/HotelManager.bin
  bin/HotelManager.bin.sha256
  doc/modelo_objetos.txt
  doc/uso_ia.txt
  README.txt
  VERSION
  run.sh
  install.sh
  uninstall.sh
```

## Instalación

```bash
tar -xzf HotelManager-<VERSION>.tar.gz
cd HotelManager-<VERSION>
./install.sh
```

Por defecto instala en:

```text
~/.local/share/HotelManager/          # aplicación y documentación
~/.local/share/HotelManager/data/     # archivos .dat
~/.local/bin/hotelmanager             # comando de arranque
~/.local/share/applications/hotelmanager.desktop
```

Se puede cambiar el destino con `PREFIX`:

```bash
PREFIX=/opt/hotelmanager ./install.sh
```

Si `~/.local/bin` no está en el `PATH`, el script lo indica al final.

## Ejecución

```bash
hotelmanager
```

Los archivos `.dat` se crean en `~/.local/share/HotelManager/data`, no en el
directorio desde el que se invoca el comando. Para usar otro directorio:

```bash
HOTELMANAGER_DATA_DIR=/ruta/otra hotelmanager
```

También se puede ejecutar sin instalar, desde la carpeta descomprimida:

```bash
./run.sh
```

En ese modo los datos van a `./data`.

## Desinstalación

```bash
./uninstall.sh
```

Por defecto conserva los `.dat`. Para borrar también los datos:

```bash
./uninstall.sh --purge
```

## Notas

- No se versiona el binario en GitHub; se publica como release asset.
- Los scripts requieren `bash`, `g++`, `wx-config` y `tar`.
- No se usa `sudo` ni se escriben archivos del programa fuera de `$HOME`
  salvo que se especifique otro `PREFIX`.
