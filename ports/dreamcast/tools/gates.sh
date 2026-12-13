#!/bin/bash
# lead 16 MiB gate chain on snapshot bN: snapshot build/, then title_idle + DR + bgm in parallel, then 0x12, VMU save/reload
# 16 MiB gate chain for build N (lead, 2026-12-10): snapshot build/ -> build-snap/bN, then title_idle, title_bgm,
# stock-Flycast boot (FLYCAST_FULLMMU=0), Dragon Road (+bench, PNG every 60 fields), stage 0x12, VMU save + reload.
N=$1; cd /home/wobbles/Desktop/unleashedps2/repo/ports/dreamcast
[ -f build-snap/unleashed_b$N.elf ] || { mkdir -p build-snap; cp build/unleashed.elf build-snap/unleashed_b$N.elf; rm -rf build-snap/b${N}_gdi; cp -a build/gdi build-snap/b${N}_gdi; }
G=build-snap/b${N}_gdi/disc.gdi; E=build-snap/unleashed_b$N.elf; R=build/run_b$N; rm -rf $R; mkdir -p $R
RS="python3 tools/input/run_script.py"
( FLYCAST_PRIO=1 timeout 2700 $RS tests/stage/dragon_road_a1.pad $G --out $R/dr --png-every 600 --wall 2400 > $R/dr.log 2>&1; echo "dr: $(grep RESULT $R/dr.log) faults $(grep -a -c FAULT $R/dr/serial.txt)"; (. ./env.sh >/dev/null 2>&1; python3 tests/stage/bench.py $R/dr --elf $E > $R/dr_bench.txt 2>&1); tail -12 $R/dr_bench.txt ) &
( FLYCAST_PRIO=0 timeout 1800 $RS tests/aica/title_idle.pad $G --out $R/idle --wall 1500 > $R/idle.log 2>&1; echo "idle: $(grep RESULT $R/idle.log)" ) &
( FLYCAST_PRIO=0 timeout 1800 $RS tests/aica/title_bgm.pad $G --out $R/bgm --wall 1500 > $R/bgm.log 2>&1; echo "bgm: $(grep RESULT $R/bgm.log)" ) &
( FLYCAST_FULLMMU=0 timeout 1800 $RS tests/aica/title_idle.pad $G --out $R/stock --wall 1500 > $R/stock.log 2>&1; echo "stock-flycast idle: $(grep RESULT $R/stock.log) | $(grep -a -m1 "MMU check" $R/stock/serial.txt)" ) &
wait
( FLYCAST_PRIO=1 timeout 2700 $RS build-stage/pads/stage_0x12.pad $G --out $R/s12 --wall 2400 > $R/s12.log 2>&1; echo "s12: $(grep RESULT $R/s12.log) faults $(grep -a -c FAULT $R/s12/serial.txt)" ) &
( mkdir -p $R/vmu; FLYCAST_FULLMMU=1 timeout 1800 $RS tests/vmu/game/b19_save.pad $G --system $R/vmu/sys --out $R/vmu/save --wall 1500 --png-every 600 --opt reicast_vmu1_screen_display=enabled --opt reicast_vmu1_screen_size_mult=2x > $R/vmu/save.log 2>&1; echo "b19_save: $(grep RESULT $R/vmu/save.log)"
  cp -a $R/vmu/sys $R/vmu/sys2; FLYCAST_FULLMMU=1 timeout 1800 $RS tests/vmu/game/b19_reload.pad $G --system $R/vmu/sys2 --out $R/vmu/reload --wall 1500 --png-every 600 --opt reicast_vmu1_screen_display=enabled --opt reicast_vmu1_screen_size_mult=2x > $R/vmu/reload.log 2>&1; echo "b19_reload: $(grep RESULT $R/vmu/reload.log)" ) &
wait
for f in $R/*/serial.txt $R/vmu/*/serial.txt; do [ -f $f ] && echo "$f: $(grep -a -E 'FATAL|HEAP EXHAUSTED|no memory|not IOP memory|Out of memory' $f | head -1 | cut -c1-140)"; done
