#!/bin/sh
# printf / puts from a handler while another thread holds newlib's stdout lock: tests/asm_c/dbgio/stdout_lock.sh [OUT_DIR]
# stdout_lock.c, cases 1 (vblank interrupt), 2 (trap exception), 3 (thread with interrupts masked), each with the wraps of printf and puts
# as in the Makefile (must end; 510 characters of a long line; the other thread never runs) and without them (must hang).
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../../.." && pwd); cd "$PORT"
. ./env.sh >/dev/null 2>&1
O=${1:-build-sh4/stdout_lock}; mkdir -p $O; r=0
for c in 1 2 3; do for v in new old; do
  x=; [ $v = new ] && x="-Wl,--wrap=printf -Wl,--wrap=puts"
  kos-cc $KOS_CFLAGS -Isrc -Wall -O2 -DCASE=$c -o $O/$v$c.elf $T/stdout_lock.c src/platform/dc_dbgio.c -Wl,--wrap=arch_abort -Wl,--wrap=arch_reboot $x
  python3 tools/input/run_script.py $T/stdout_lock.pad $O/$v$c.elf --out $O/run_$v$c --wall 240 > $O/run_$v$c.log 2>&1 || true
  tr -d '\r' < $O/run_$v$c/serial.txt > $O/$v$c.txt
  ok=1
  if [ $v = old ]; then grep -q "^LOCK start" $O/$v$c.txt && ! grep -q '^LOCK DONE' $O/$v$c.txt || ok=0
  elif [ $c = 3 ]; then grep -q '^LOCK DONE' $O/$v$c.txt && grep -q '^LOCK other thread ran 0 times' $O/$v$c.txt || ok=0
  else grep -q '^LOCK DONE' $O/$v$c.txt && grep -q '^LOCK after 20 1 511 512 700' $O/$v$c.txt && [ "$(grep -cE '^x{510}$' $O/$v$c.txt)" = 3 ] || ok=0; fi
  [ $ok = 1 ] && echo "case $c $v: as expected" || { echo "case $c $v: FAIL"; r=1; }
done; done
[ $r = 0 ] && echo "stdout lock test: PASS" || echo "stdout lock test: FAIL"
exit $r
