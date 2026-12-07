#!/usr/bin/env bash
set -euo pipefail

# Fallback writable TeX cache when running in restricted environments
export TEXMFVAR="${TEXMFVAR:-/tmp/texmf-var}"
export TEXMFCACHE="${TEXMFCACHE:-/tmp/texmf-cache}"
mkdir -p "$TEXMFVAR" "$TEXMFCACHE"

dvilualatex --output-format=pdf -interaction=nonstopmode main.tex
biber main
dvilualatex --output-format=pdf -interaction=nonstopmode main.tex
dvilualatex --output-format=pdf -interaction=nonstopmode main.tex
cp -f main.pdf ../25120092_W06.pdf
