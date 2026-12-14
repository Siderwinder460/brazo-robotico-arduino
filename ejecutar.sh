#!/usr/bin/env bash
set -euo pipefail
raiz="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
if ! command -v simulide >/dev/null 2>&1; then
    printf '%s\n' 'No se encontró SimulIDE en PATH. Consulta README.md.' >&2
    exit 1
fi
# El circuito original busca el firmware por nombre en su misma carpeta.
demo="$(mktemp -d "${TMPDIR:-/tmp}/brazo-robotico.XXXXXXXX")"
trap 'rm -rf -- "$demo"' EXIT
cp -- "$raiz/circuito/BRAZO_SINCRASHEO.sim1" "$demo/"
cp -- "$raiz/binario/brazo_robotico.ino.hex" "$demo/"
cd -- "$demo"
printf 'Carpeta temporal de la demo: %s\n' "$demo"
simulide BRAZO_SINCRASHEO.sim1
