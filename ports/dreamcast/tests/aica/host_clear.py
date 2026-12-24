"""Host test: the sound thread's three clear loops (src/aica/tools/irx2c.py NATIVE_C n_status_clear): 300,000 random status blocks; the block
afterwards is the one the module's own loops (0xA900..0xAB14) leave, and every 32-byte group that changed is marked in iop_dm[] (the copy to
the EE looks at marked groups only). Controls: the second mark left out, the 64-byte run one word short: both must fail.
usage: python3 tests/aica/host_clear.py (cc needed)"""
import os, re, subprocess, sys, tempfile
D = os.path.dirname(os.path.abspath(__file__))
s = open(D + '/../../src/aica/tools/irx2c.py').read()
i = s.index('static __attribute__((noinline)) void n_status_clear(void) {'); f = s[i:s.index('\n}\n', i) + 3]
T = '''#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint8_t u8; typedef uint32_t u32; typedef u32 __attribute__((may_alias)) u32a;
static u8 blk[0x3080] __attribute__((aligned(32))), old[0x3080], ref[0x3080], iop_dm[1216];
#define DLO ((uintptr_t)blk)
%s
int main(void) {
    long bad = 0, marks = 0;
    for (long t = 0; t < 300000; t++) {
        srand(t); int d = rand() %% 4;
        for (int i = 11200; i < 12416; i++) blk[i] = d == 0 ? rand() : d == 1 ? (rand() %% 40 ? 0 : rand()) : d == 2 ? 0 : rand() %% 300 ? 0 : 1;
        if (d == 2) blk[11277 + rand() %% 1090] = 1;
        memcpy(old, blk, sizeof blk); memcpy(ref, blk, sizeof blk); memset(iop_dm, 0, sizeof iop_dm);
        for (int k = 0; k < 256; k++) ref[11277 + 4 * k] = 0;
        for (int k = 0; k < 48; k++) ref[12316 + k] = ref[12300 + k] = 0;
        n_status_clear();
        int b = memcmp(blk, ref, sizeof blk) != 0;
        for (int g = 0; g < 0x3080 / 32; g++) { marks += iop_dm[g]; if (!iop_dm[g] && memcmp(blk + 32 * g, old + 32 * g, 32)) b = 1; }
        bad += b;
    }
    printf("%%ld marks, %%ld of 300000 states wrong\\n", marks, bad); return bad != 0;
}
'''
def run(f):
    with tempfile.TemporaryDirectory() as d:
        open(d + '/t.c', 'w').write(T % f)
        subprocess.run(['cc', '-O1', '-w', d + '/t.c', '-o', d + '/t'], check=True)
        r = subprocess.run([d + '/t'], capture_output=True, text=True); return r.returncode, r.stdout.strip()
ok = True
for n, a, b, want in (('tree', '', '', 0), ('control 1', ' iop_dm[(o + 28u) >> 5] = 1;', '', 1), ('control 2', 'o < 12364u', 'o < 12360u', 1)):
    if a and f.count(a) != 1: sys.exit('control anchor not found: ' + a)
    rc, o = run(f.replace(a, b) if a else f); ok &= rc == want; print(f'host_clear: {n}: {o}' + (' (must fail)' if want else ''))
print('host_clear:', 'PASS' if ok else 'FAIL'); sys.exit(not ok)
