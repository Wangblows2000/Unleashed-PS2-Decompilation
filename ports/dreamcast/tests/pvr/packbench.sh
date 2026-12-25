#!/bin/bash
# packbench.sh ELF DUMP.ram... : cycles per pool entry of ta_pack and of the pointer estimate (tests/pvr/packbench.c) in the cache
# simulator (docs/SH4_PERF.md), on the OP list in the TA pool of game RAM dumps (input script "dump NAME", run of ELF).
# FLYCAST_SIM: directory with the simulator core; FLYCAST_HEADLESS: the front end.  SRC: src/pvr of another tree.
set -e
cd "$(dirname "$0")/../.."; . ./env.sh > /dev/null
E=$1; shift; S=${SRC:-src/pvr}; O=build-pvr/packbench; rm -rf $O; mkdir -p $O/system/dc
python3 - "$E" $O/c.bin "$@" <<'P'
import struct, subprocess, sys
sy = {p[2].lstrip('_'): (int(p[0], 16) & 0x1FFFFFFF) - 0x0C000000 for p in (l.split() for l in subprocess.run(['sh-elf-nm', sys.argv[1]], capture_output=True, text=True).stdout.splitlines()) if len(p) == 3}
o = open(sys.argv[2], 'wb')
for f in sys.argv[3:]:
    r = open(f, 'rb').read(); n = struct.unpack_from('<I', r, sy['ta_cnt'])[0]; c = struct.unpack_from('<32H', r, sy['ta_chunk'])
    b = b''.join(r[sy['ta_pool'] + 4096 * c[k]:][:4096] for k in range((n + 127) // 128))[:32 * n]
    while n and b[32 * n - 29] >> 4 != 15: n -= 1                      # up to the last closed strip
    if n > 500: o.write(struct.pack('<8I', n, *[0] * 7) + b[:32 * n])
P
{ sed -n '/^static uint16_t ta_freec\[/p; /^static void pool_reset(/,/^}/p; /^uint32_t ta_lim = /p' $S/pvr_ta.c
  sed -n '/^uint32_t \*ta_grow(/,/^}/p' $S/pvr_ta.c | sed '/^    const dc_dma_ticket t = /,/return grow_wait/d'   # (no DMA here: ta_dma.sh)
  sed -n '/^uint16_t ta_opb_tile/,/^_Static_assert(TA_OPB_OP/p; /^void ta_release(/,/^}/p' $S/pvr_ta.c; } > $O/pool.inc
sed -n '/^static inline uint32_t \*ta_at(/,/^static void strm_lim(/p' $S/gs_pvr.c | sed '$d' > $O/pack.inc
printf '\t.section .data\n\t.balign 32\n\t.global _pb_data, _pb_end\n_pb_data:\n\t.incbin "%s"\n_pb_end:\n' $O/c.bin > $O/c.S
kos-cc $KOS_CFLAGS -g0 -w -I$O -I$S tests/pvr/packbench.c $O/c.S -o $O/t.elf
A=$(sh-elf-nm $O/t.elf | awk '$3=="_pb_upd"{print $1}')
D=${FLYCAST_SIM:-$HOME/src/flycast-cachesim/build-lr}; H=${FLYCAST_HEADLESS:-$HOME/src/flycast-wg/flycast-headless}
echo "field 0 mark go" > $O/input.log
(cd $O && FLYCAST_FULLMMU=1 FLYCAST_SERIAL_CONSOLE=1 FLYCAST_CACHESIM="mark=go@100;updates=3;updaddr=$A" ionice -c3 nice -n 10 timeout 300 $H --core $D/flycast_libretro.so \
  --content $PWD/t.elf --out $PWD --system $PWD/system --fields 500 --wall-limit 280 --png-every 100000 --opt reicast_hle_bios=enabled \
  --opt reicast_threaded_rendering=disabled > stdout.txt 2> stderr.txt) || true
grep -ha PACKBENCH $O/serial.txt $O/stdout.txt | sort -u
python3 - $O <<'P'
import bisect, re, subprocess, sys
o = sys.argv[1]; g = re.search(r'pools (\d+) entries (\d+)', open(o + '/serial.txt', errors='replace').read() + open(o + '/stdout.txt', errors='replace').read()); n = float(g.group(2))
S = sorted((int(p[0], 16) & 0x1fffffff, p[2].lstrip('_')) for p in (l.split() for l in subprocess.run(['sh-elf-nm', o + '/t.elf'], capture_output=True, text=True).stdout.splitlines()) if len(p) == 3 and p[1] in 'tT')
A = [a for a, _ in S]; R = {}; u = 1; e0 = dict((b, a) for a, b in S)['pb_est']
for l in open(o + '/cachesim_0.txt'):
    t = l.split()
    if t[0] == 'P' and int(t[1], 16) & 0x1fffffff == e0: u = int(t[2]) / float(g.group(1))   # rounds
    if t[0] == 'P':
        v = list(map(int, t[2:])) + [0]; i = bisect.bisect_right(A, int(t[1], 16) & 0x1fffffff) - 1; r = R.setdefault(S[i][1], [0] * 8)
        for k, j in enumerate((0, 2, 4, 7, 8, 9, 11)): r[k] += v[j]
print('%d entries a round, %.2f rounds; per entry: instr, read misses, write-backs | issue + I-miss + D-miss + latency = cycles' % (n, u))
for f, r in sorted(R.items(), key=lambda x: -sum(x[1][3:]))[:8]:
    x = [q / u / n for q in r]; print('  %-20s %6.1f %5.2f %5.2f | %6.1f %5.1f %5.1f %5.1f = %6.1f' % (f, *x[:7], sum(x[3:7])))
P
