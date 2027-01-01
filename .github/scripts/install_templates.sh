#!/usr/bin/env bash
# install_templates.sh check                    dice de donde sale cada template, o falla si falta alguno
# install_templates.sh install <carpeta>        los descarga ahi, con el nombre que busca Godot
#
# Se buscan en los releases de este repo y, si no, en los de godot_template: un juego con la
# configuracion por defecto no tiene que compilar nada.
# Entorno: GH_TOKEN, REPO, SHARED_REPO, TAG, FILES
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/retry.sh"

assets() { gh api "repos/$1/releases/tags/$TAG" --jq '.assets[].name' 2>/dev/null || true; }
OWN=$(assets "$REPO"); SHARED=""
[ "$SHARED_REPO" = "$REPO" ] || SHARED=$(assets "$SHARED_REPO")

missing=""
for f in $FILES; do
  if grep -qxF -- "$f.template.zip" <<< "$OWN"; then from=$REPO
  elif grep -qxF -- "$f.template.zip" <<< "$SHARED"; then from=$SHARED_REPO
  else missing="$missing $f"; continue; fi
  echo "✅ $f ($from, $TAG)"
  [ "$1" = install ] || continue
  mkdir -p "$2"
  retry gh release download "$TAG" --repo "$from" --pattern "$f.template.zip" --output template.zip --clobber
  unzip -q -o template.zip -d "$2"
  rm -f template.zip
done
if [ -n "$missing" ]; then
  echo "::error::Faltan templates para la configuracion actual de game.toml ($TAG):$missing"
  echo "::error::Lanza 'Build Export Templates' (con 'solo' si falta una plataforma) y repite."
  exit 1
fi
