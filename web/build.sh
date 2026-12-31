#!/bin/bash
# versione web: un solo file index.html
set -e; cd "$(dirname "$0")/.."; mkdir -p out
clang --target=wasm32 -O3 -nostdlib -ffast-math -fno-builtin-memset -fno-builtin-memcpy -Wall -Wno-unused -Wno-misleading-indentation $X -Wl,--no-entry -Wl,--allow-undefined -Wl,-z,stack-size=262144 $(for f in core_init core_aspect core_touch core_frame core_state core_voicebuf core_voice core_voiceon; do echo -Wl,--export=$f; done) -Wl,--export-memory src/core.c web/wasm.c -o out/gioco.wasm
python3 - <<'P'
import base64
s=open('web/shell.html').read().replace('@@WASM@@',base64.b64encode(open('out/gioco.wasm','rb').read()).decode()); open('out/index.html','w').write(s); print('index.html',len(s)//1024,'KB')
P
