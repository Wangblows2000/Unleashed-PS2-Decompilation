#!/bin/sh
# fskip_save.sh DISC.gdi ELF OUTDIR [off|auto]: a RELEASE disc obeys the saved Frame Skip setting. off: run 1 picks Off in the options and saves, run 2
# boots again with that VMU and plays 0x06, with a fall and the restart after it; auto: run 2 alone, with a new VMU (the default). No serial needed: words of
# the game's RAM. Checked over the play: the settings byte, dc_fskip_mode, and pictures presented (dc_gfx_stats.frames) against game updates.
# Environment as for run_script.py (FLYCAST_DIR, FLYCAST_INPUT_FE, ..).
set -e
cd "$(dirname "$0")/../.."
G=$1 E=$2 O=$3 K=${4:-off}; mkdir -p "$O"; RUN_ELF=$E; export RUN_ELF
sym() { python3 - "$E" "$1" <<'P'
import sys
sys.path.insert(0,'tools/input'); sys.dont_write_bytecode=True
from run_script import elf_symbols
print('0x%08X'%(elf_symbols(sys.argv[1])['_'+sys.argv[2]]+(40 if sys.argv[2]=='dc_gfx_stats' else 0)))
P
}
M=$(sym dc_fskip_mode) F=$(sym dc_gfx_stats)
P=tests/input/game/.fskip_play.$$.pad; trap 'rm -f $P' EXIT
{ cat <<P
include common/boot_to_title.pad
trace 0x008737F8 settings
trace $M mode
trace $F frames
trace 0x00874524 updates
poke 0x0087F7B0 6
poke 0x0087F7B4 0
poke 0x0087F7B8 11
poke 0x0087F7BC 0
poke 0x0087F7C0 0
poke 0x0087F7C4 0
poke 0x0087F7C8 0
poke 0x0087F7D4 0
poke 0x0087452C 4
poke 0x0087F874 1
wait_mode actionsonic 3000
wait 1500
mark play
stick 0 -128
wait 600
mark fall
poke 0x00875DE4,0x54 0xC4FA0000
poke 0x00875DE4,0xB4 0xC4FA0000
wait 900
mark end
end
P
} > $P
run() { python3 tools/input/run_script.py "$1" "$G" --out "$O/$2" --system "$O/sys_$K" --png-every 0 --wall 6000 --mem 1300; }
rm -rf "$O/sys_$K"
[ $K = auto ] || run tests/input/game/fskip_off_save.pad save_$K
run $P play_$K
python3 - "$O/play_$K" $K <<'P'
import sys,re
D,K=sys.argv[1:]; T={}
for l in open(D+'/memtrace.csv'):
    f,k,v=l.strip().split(',')
    if k!='name': T.setdefault(k,[]).append((int(f),int(v)))
m={}
for l in open(D+'/input.log'):
    x=re.match(r'field (\d+) mark (play|fall|end)$',l.strip())
    if x: m[x[2]]=int(x[1])
at=lambda k,f:[v for g,v in T[k] if g<=f][-1]
bad=0
for a,b in(('play','fall'),('fall','end')):
    A,B=m[a],m[b]; u=at('updates',B)-at('updates',A); p=at('frames',B)-at('frames',A)
    md={at('mode',A)}|{v for g,v in T['mode'] if A<=g<=B}; s=at('settings',B)>>24&255
    print('%s..%s: %d updates, %d pictures, setting %d, mode %s'%(a,b,u,p,s,sorted(v-(1<<32) if v>>31 else v for v in md)))
    if u<100: bad=1; print('  too few updates')
    if K=='off' and (s!=0 or md!={0} or p<u-8): bad=1     # a load screen's updates draw nothing
    if K=='auto' and (s!=1 or md!={0xFFFFFFFF} or p>=u*0.9): bad=1
print('fskip_save %s: %s'%(K,'FAIL' if bad else 'PASS')); sys.exit(bad)
P
