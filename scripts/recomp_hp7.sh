#!/bin/sh
# Recompile game-hp7/files/default.xex into ppc-hp7/ (from the repo root).
set -e
mkdir -p ppc-hp7
tools/XenonRecomp/build/XenonRecomp/XenonRecomp config/hp7/hp7.toml tools/XenonRecomp/XenonUtils/ppc_context.h > game-hp7/survey/recomp.log 2>&1 || true
grep FATAL game-hp7/survey/recomp.log | sed -E 's/[0-9A-F]{8}/X/g' | sort | uniq -c | sort -rn | head
