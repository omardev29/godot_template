#!/usr/bin/env bash
# retry.sh — reintento con backoff exponencial para operaciones de red.
#
# POR QUE EXISTE: la mayoria de fallos de CI a las 3 de la manana no son bugs,
# son fallos transitorios: un mirror de apt que no responde, un 502 de un registro,
# un DNS lento. Reintentar tres veces convierte casi todos en ruido invisible.
#
# Lo que NO hace: enmascarar fallos reales. Si algo falla tres veces con backoff,
# esta roto de verdad y el job debe caer.
#
# Uso:
#   source .github/scripts/retry.sh
#   retry curl -fsSL -o algo.tar.gz https://...
#   retry gh release download "tag" --repo owner/repo --pattern '*.zip'
#   RETRY_MAX=5 RETRY_DELAY=10 retry apt-get update

retry() {
  local max="${RETRY_MAX:-3}"
  local delay="${RETRY_DELAY:-5}"
  local n=1
  local rc=0

  while true; do
    # OJO con como se captura el codigo de salida.
    # `if cmd; then ...; fi` con cmd fallando y SIN else devuelve 0, asi que un
    # `rc=$?` DESPUES del `fi` captura 0 y no el fallo real. Eso hacia que retry()
    # devolviera 0 tras agotar los intentos: el paso quedaba en verde habiendo
    # fallado. Hay que capturarlo dentro del else.
    if "$@"; then
      rc=0
    else
      rc=$?
    fi

    if [ "$rc" -eq 0 ]; then
      # Si hubo reintentos, dejarlo dicho: un paso que necesita reintentos de
      # forma sistematica es una senal de que esa dependencia hay que eliminarla.
      if [ "$n" -gt 1 ]; then
        echo "::warning::'$1' funciono en el intento $n/$max. Si se repite, conviene fijar o cachear esa dependencia."
      fi
      return 0
    fi

    if [ "$n" -ge "$max" ]; then
      echo "::error::'$*' fallo $max veces (ultimo codigo: $rc). No es un fallo transitorio."
      return "$rc"
    fi

    echo "Intento $n/$max fallo (codigo $rc). Reintentando en ${delay}s..." >&2
    sleep "$delay"
    n=$((n + 1))
    delay=$((delay * 2))
  done
}

# Variante para apt: ademas del reintento, espera a que se libere el lock de dpkg,
# que es la otra causa clasica de fallo en runners.
retry_apt() {
  local i
  for i in 1 2 3 4 5 6; do
    if ! fuser /var/lib/dpkg/lock-frontend >/dev/null 2>&1; then break; fi
    echo "Esperando a que se libere el lock de dpkg ($i/6)..." >&2
    sleep 5
  done
  RETRY_MAX="${RETRY_MAX:-4}" RETRY_DELAY="${RETRY_DELAY:-5}" retry "$@"
}
