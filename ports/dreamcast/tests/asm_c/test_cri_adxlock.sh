#!/bin/sh
# Differential test of the native CRI ADXPS2 lock / unlock (src/platform/cri_adxlock_dc.c) against gamelink's mips2c
# translation of the original MIPS (tests/asm_c/test_cri_adxlock.cpp), plus two mutants that must be detected
# (lock without the nest reload after the syscalls; unlock reading the saved priority before GetThreadId; SJ unlock
# passing its a2 instead of a0 to the callback; owner-2 unlock thunk passing owner 4; lock skipping the server resume
# when the scheduler's combined sequence stopped after its first part). SJ ops go directly or through the six owner
# thunks. Also the CRI server handle step (0x6B47A0, dc_cri_adx_step) and mutants of its whole-pair path (no
# state-1 test; no SJ nest test; no ADX nest test; SJ owner not cleared), and the
# server tick (0x6B4888, dc_cri_adx_server) with two (a pair short; a handle not tested).
# usage (from ports/dreamcast): tools/memguard.sh 600 sh tests/asm_c/test_cri_adxlock.sh [MIPS2C_DIR] [SCENARIOS] [STEPS]
#   MIPS2C_DIR: default build/game/mips2c (a gamelink build); OUT dir: $CRI_ADXLOCK_OUT (default build-sched/cri_adxlock)
#   The game link no longer translates these units (sdk_map aliases them to the native code): a unit missing there is
#   translated here by tools/mips2c.py from gamelink's bin2asm disassembly (MIPS2C_DIR/../bin2asm/asm), else from a fresh
#   tools/bin2asm.py run (needs ~/src/venv rabbitizer).
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../.." && pwd)
M=${1:-$PORT/build/game/mips2c}; O=${CRI_ADXLOCK_OUT:-$PORT/build-sched/cri_adxlock}
mkdir -p "$O"
U="func_006A4CF0 func_006A4D78 func_006A54E8 func_006A5550 func_006C4808 func_006C4868 func_00658150 func_006580F0 func_00658160 func_006581D0 func_006581F0 func_006C48F8 func_006C4928 func_006C4958 func_006C4910 func_006C49A0 func_006C49D0 func_006B47A0 func_006B47D0 func_006B4888 func_006B07E8 func_006B0800"
objs=""
for u in $U; do
    s=$M/$u.cpp
    if [ ! -f "$s" ]; then
        a=$(dirname "$M")/bin2asm/asm/$u.cpp
        [ -f "$a" ] || { ~/src/venv/bin/python "$PORT/tools/bin2asm.py" "${u#func_}" > "$O/$u.asm.cpp"; a=$O/$u.asm.cpp; }
        MIPS2C_TRACE=0 python3 "$PORT/tools/mips2c.py" "$a" "$O/$u.m2c.cpp"; s=$O/$u.m2c.cpp
    fi
    g++ -O1 -w -fpermissive -c "$s" -o "$O/$u.o"; objs="$objs $O/$u.o"
done
N=$PORT/src/platform/cri_adxlock_dc.c
gcc -O1 -Wall -c "$N" -o "$O/native.o"
g++ -O1 -w "$T/test_cri_adxlock.cpp" $objs "$O/native.o" -o "$O/test"
"$O/test" "${2:-20000}" "${3:-40}"
grep -q '^        n = W(NEST);$' "$N" && grep -q '^            dc_ps2k_ee_change_prio((uint32_t)id, (uint32_t)W(SVPRIO));$' "$N" || { echo "mutant anchors not found"; exit 1; }
sed 's/^        n = W(NEST);$/        \/* mutant: no reload *\//' "$N" > "$O/mutant1.c"
sed 's/^            int32_t id = (int32_t)dc_ps2k_ee_get_tid();$/            int32_t sp = W(SVPRIO), id = (int32_t)dc_ps2k_ee_get_tid();/; s/^            dc_ps2k_ee_change_prio((uint32_t)id, (uint32_t)W(SVPRIO));$/            dc_ps2k_ee_change_prio((uint32_t)id, (uint32_t)sp);/' "$N" > "$O/mutant2.c"
grep -q 'W(SJU_FN + 4), a1, a0, a3' "$N" || { echo "mutant 3 anchor not found"; exit 1; }
sed 's/W(SJU_FN + 4), a1, a0, a3/W(SJU_FN + 4), a1, a2, a3/' "$N" > "$O/mutant3.c"
grep -q '^SJ_THUNK(dc_cri_sj_unlock_o2, dc_cri_sj_unlock, 2u)' "$N" || { echo "mutant 4 anchor not found"; exit 1; }
sed 's/^SJ_THUNK(dc_cri_sj_unlock_o2, dc_cri_sj_unlock, 2u)/SJ_THUNK(dc_cri_sj_unlock_o2, dc_cri_sj_unlock, 4u)/' "$N" > "$O/mutant4.c"
grep -q '^        if (k < 2) dc_cri_adxps2_resume_srv(W(SRVTID));$' "$N" || { echo "mutant 5 anchor not found"; exit 1; }
sed 's/^        if (k < 2) dc_cri_adxps2_resume_srv(W(SRVTID));$/        if (!k) dc_cri_adxps2_resume_srv(W(SRVTID));/' "$N" > "$O/mutant5.c"   # lock: no resume after part 1
grep -q '^    if (st == 1) return 0;$' "$N" && grep -q '&& !W(SJ_NEST) && !W(NEST)$' "$N" && grep -q '&& adx_idle(32 - i)) {$' "$N" \
    && grep -q '^    W(SJ_OWNER) = 0;   /\* set 1 by the lock' "$N" || { echo "mutant 6-11 anchors not found"; exit 1; }
sed 's/^    if (st == 1) return 0;$//' "$N" > "$O/mutant6.c"                                  # step: state 1 taken as quiet
sed 's/&& !W(SJ_NEST) && !W(NEST)$/\&\& !W(NEST)/' "$N" > "$O/mutant7.c"                     # step: no SJ nest test
sed 's/&& !W(SJ_NEST) && !W(NEST)$/\&\& !W(SJ_NEST)/' "$N" > "$O/mutant8.c"                  # step: no ADX nest test
sed 's/^    W(SJ_OWNER) = 0;   \/\* set 1 by the lock.*$//' "$N" > "$O/mutant9.c"                                       # step: SJ owner kept
sed 's/&& adx_idle(32 - i)) {$/\&\& adx_idle(31 - i)) {/' "$N" > "$O/mutant10.c"                 # tick: one pair short
sed 's/&& adx_quiet(ADX_H0 + 3 \* 0x32Cu)//' "$N" > "$O/mutant11.c"                           # tick: handle 3 not tested
for m in 1 2 3 4 5 6 7 8 9 10 11; do
    gcc -O1 -w -c "$O/mutant$m.c" -o "$O/mutant$m.o"
    g++ -O1 -w "$T/test_cri_adxlock.cpp" $objs "$O/mutant$m.o" -o "$O/test_mutant$m"
    if "$O/test_mutant$m" 20000 40 > "$O/mutant$m.log"; then echo "mutant $m NOT detected"; exit 1; fi
    echo "mutant $m differs as required: $(head -1 "$O/mutant$m.log")"
done
echo "test_cri_adxlock: PASS"
