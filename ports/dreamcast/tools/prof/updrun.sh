#!/bin/sh
# updrun.sh TAG PAD GDI ELF 'mark=TEXT@FIELDS;updates=N' [PVRMS]: one run of the cache simulator (Flycast fork, branch hw-model) that
# writes OUT/cachesim_K.txt and the per-update log OUT/cachesim_K.upd for tools/prof/ab.py. Run it in the port root on the Deck, sh-elf-nm in PATH.
# PVRMS 'TEXT@RENDER_MS+COPY_MS;...': the PVR's render time from the input.log line holding TEXT on (pvr_fill's estimate); empty: Flycast's own.
# FLYCAST_GDLAT=0 in the environment: another disc speed, i.e. the same updates at other moments (the self check of ab.py).
N=$(sh-elf-nm "$4"); a() { echo "$N" | awk -v s="$1" '$3==s{print $1; exit}'; }
export FLYCAST_DIR=${FLYCAST_DIR:-$HOME/Downloads/saturncast-linux-x64/flycast-model-keep2} FLYCAST_PVRMS="$6"
export FLYCAST_CACHESIM="$5;thd=$(a _thd_current);int=$(a _inside_int);lbl=336;state=0077f518+0077f51c"
exec python3 tools/input/run_script.py "$2" "$3" --out build-deck-run/$1 --wall 4000 --png-every 0
