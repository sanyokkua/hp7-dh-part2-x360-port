#!/bin/sh
# Recompile game-hp7b/files/default.xex into ppc-hp7b/ (from the repo root).
set -e
mkdir -p ppc-hp7b
tools/XenonRecomp/build/XenonRecomp/XenonRecomp config/hp7b/hp7b.toml tools/XenonRecomp/XenonUtils/ppc_context.h > game-hp7b/survey/recomp.log 2>&1 || true
grep FATAL game-hp7b/survey/recomp.log | sed -E 's/[0-9A-F]{8}/X/g' | sort | uniq -c | sort -rn | head
