#!/bin/sh
# VMU workstream emulator runner (run from ports/dreamcast after: make -f tests/vmu/Makefile elfs).
# Unlike tools/run_flycast.sh this keeps the --system directory (flycast's VMU image vmu_save_A1.bin) between
# runs, so the multi-phase test sees its own earlier saves after an emulator restart. Phase 2 is stopped by the
# runner right after the KILL-th VMU block write of an overwrite (simulated power loss / VMU pulled mid-write).
#   sh tests/vmu/run_dc.sh                      phases 1-5 for each VARIANT (default: vmutest vmutest_sync), no-VMU run
#   KILLS="1 20 46 47 48 49 50" sh tests/vmu/run_dc.sh kills    phases 1-3 once per kill point (fresh VMU each)
#   KILL=999 VARIANTS=vmutest sh tests/vmu/run_dc.sh trace      phases 1-2 without kill, full write trace
#   sh tests/vmu/run_dc.sh hotplug              VMU pulled at idle and at the 10th block write of an overwrite
#   sh tests/vmu/run_dc.sh two                  VMUs in A1 and A2: PS2 port 1 = second card (phase 1 + restart)
F=${FLYCAST_DIR:-$HOME/Downloads/saturncast-linux-x64/flycast}
B=build-vmu
H=$B/flycast-headless-vmu   # private frontend copy: attaches the expansion-slot devices (see mkfrontend.py)
[ -x $H ] || python3 tests/vmu/mkfrontend.py ${FLYCAST_SRC:-$HOME/src/flycast} \
    ${FRONTEND_C:-$HOME/Downloads/saturncast-linux-x64/tools/flycast/frontend.c} $H || exit 1
OPTS="--opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled --opt reicast_emulate_framebuffer=enabled"
one() {   # one <elf> <sysdir> <outdir> <until-text> [extra opts]
    elf=$1; sys=$2; out=$3; until=$4; shift 4
    rm -rf "$out"; mkdir -p "$out" "$sys/dc"
    FLYCAST_SERIAL_CONSOLE=1 timeout ${TMO:-600} $H --core "$F/flycast_libretro.so" --content "$elf" \
        --out "$out" --system "$sys" --fields ${FIELDS:-60000} --wall-limit ${WALL:-500} --until-serial "$until" \
        $OPTS "$@" > "$out/stdout.txt" 2> "$out/stderr.txt"
    grep -h "VMUTEST\|VMU:" "$out/serial.txt" 2>/dev/null | grep -v "VMU: wblk\|^VMUTEST: maple\|VMU: getdir icon.sys"
    grep -h "VMU: wblk" "$out/serial.txt" 2>/dev/null | ${WBLK:-tail -2}
}
phases() {   # phases <variant> <sysdir> <kill> <last phase>
    v=$1; sys=$2; k=$3; rm -rf "$sys"
    for ph in $(seq 1 $4); do
        echo "=== $v phase run $ph${k:+ (kill at block write $k)}"
        if [ $ph = 2 ] && [ "$k" != 999 ]; then one $B/$v.elf $sys $B/run_$v/p$ph "VMU: wblk $k "
        else one $B/$v.elf $sys $B/run_$v/p$ph "VMUTEST: EXIT"; fi
    done
}
case "$1" in
kills) for k in ${KILLS:-1 20 46 47 48 49 50}; do phases vmutest $B/sys_kill "$k" 3 | grep "phase run\|wblk\|after kill\|RESULT\|FAIL\|free clusters"; done ;;
hotplug) S="reicast_device_port1_slot1"
    one $B/vmutest_hotplug.elf $B/sys_hotplug $B/run_hotplug "VMUTEST: EXIT" \
        --opt-on-serial "VMUTEST: PULL1|$S=None" --opt-on-serial "VMUTEST: PLUG1|$S=VMU" \
        --opt-on-serial "VMU: wblk 10 |$S=None" --opt-on-serial "VMUTEST: PLUG2|$S=VMU"
    grep "option" $B/run_hotplug/harness.log ;;
two) rm -rf $B/sys_two
    for r in 1 2; do echo "=== two VMUs, run $r"; one $B/vmutest.elf $B/sys_two $B/run_two "VMUTEST: EXIT" \
        --opt reicast_device_port1_slot2=VMU | grep "port 1\|RESULT\|FAIL\|PHASE"; done
    ls $B/sys_two/dc ;;
trace) WBLK=cat phases ${VARIANTS:-vmutest} $B/sys_trace 999 2 ;;
*)  for v in ${VARIANTS:-vmutest vmutest_sync}; do phases $v $B/sys_$v ${KILL:-20} 5; done
    echo "=== no VMU"
    one $B/vmutest_novmu.elf $B/sys_novmu $B/run_novmu "VMUTEST: EXIT" \
        --opt reicast_device_port1_slot1=None --opt reicast_device_port1_slot2=None ;;
esac
