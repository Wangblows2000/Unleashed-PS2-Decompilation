#!/bin/bash
# tests/vu1/two_undrawn.sh [dc_strip.c]: strip_two when the first layer's state draws nothing: the second layer must get whole()'s answer for ITS mesh, not the one kept from an earlier mesh.
# dc_strip.c whole on the host, whole(), rows(), two_ok(), layer(), ran() as stand-ins, strip_run cut off behind the answer.  Control (must FAIL): BREAK=1, the line that forgets the old answer out.
set -e
cd "$(dirname "$0")/../.."; S=${1:-src/platform/dc_strip.c}; T=$(mktemp -d "${TMPDIR:-/tmp}/two_undrawn.XXXXXX"); trap 'rm -r "${T:?}"' EXIT
python3 - "$S" $T/s.c "${BREAK:-}" <<'P'
import re, sys
s = open(sys.argv[1]).read()
for f in ('whole', 'rows', 'two_ok', 'layer', 'ran'):          # the definition gets another name, the calls go to the stand-in
    s, n = re.subn(r'^((?:NI|AI|static)[^\n;=]*?\b)' + f + r'\((?=[^\n]*\{)', r'\1' + f + '_x(', s, flags=re.M); assert n == 1, (f, n)
a = '        const uint32_t deep = in & W_DEEP, cut = in >> 4;\n'; assert s.count(a) == 1
s = s.replace(a, '        seen(fam, h, in); drew = 1; *pp += sw * h->nv; return nt;\n' + a)
s = s.replace('ta_free_chunks()', '4u')                       # (no pool here: slice()'s small slices)
if sys.argv[3]:
    s, n = re.subn(r'\n        L1\.lo = -3\.0e38f;[^\n]*', '', s); assert n == 1
while True:                                                    # the SH-4's instructions: out (nothing of them is on the way tested)
    m = re.search(r'(?:__)?\basm(?:__)?\s*(?:volatile|__volatile__)?\s*\(', s) or re.search(r'__asm__\s*(?:volatile|__volatile__)?\s*\(', s)
    if not m: break
    k, d, q = m.end(), 1, 0
    while d:
        c = s[k]
        if q: k += c == '\\'; q = c != '"'
        elif c == '"': q = 1
        else: d += (c == '(') - (c == ')')
        k += 1
    s = s[:m.start()] + s[k:]
j = min(m.start() for m in re.finditer(r'^(?:NI|AI|static)[^\n;=]*?_x\(', s, flags=re.M))
s = s[:j] + '''static uint32_t whole(const dc_nm1_t *, uint32_t); static int rows(const dc_vu1_t *, uint32_t), two_ok(const dc_vu1_t *, uint32_t);
static void layer(dc_vu1_t *, int), ran(dc_vu1_t *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t), seen(uint32_t, const dc_nm1_t *, uint32_t);
''' + s[j:]
open(sys.argv[2], 'w').write(s)
P
cat > $T/t.c <<'C'
#include "s.c"
#include <stdio.h>
#define D(x) __typeof__(x) x;
D(dc_skin_uvmax) D(dc_skin_more) D(dc_skin_mesh) D(dc_tp_n) D(dc_vu1_cnew) D(dc_vu1_kgen) D(dc_vu1_cur_prog) D(dc_vu1_noted) D(dc_vu1_ta_on) D(dc_vu1_ta_sopen) D(dc_vu1n_bfp) D(dc_vu1n_fb_g) D(dc_vu1n_fb_gen)
D(dc_vu1n_fb_k) D(dc_vu1n_fb_last) D(dc_vu1n_fb_n) D(dc_vu1n_ivb) D(gs_pvr_vu_fgen) D(gs_pvr_vu_froom) D(gs_pvr_uv_next) D(dc_vu1)
static int lay, off, bad, asked, looked; static uint32_t want;
static uint32_t whole(const dc_nm1_t *h, uint32_t nc) { asked++; return (uint32_t)h->grid[0]; }
static int rows(const dc_vu1_t *v, uint32_t k) { S.r->gen = dc_vu1_kgen; S.r->fam = k; S.r->gz = v->mem[506].u[2]; S.r->gw = v->mem[506].u[3]; S.r->cull = PVR_CULLING_SMALL; S.r->orth = 0; return 1; }
static int two_ok(const dc_vu1_t *v, uint32_t p) { return 1; }
static void layer(dc_vu1_t *v, int l) { lay = l; }
static void ran(dc_vu1_t *v, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) { }
static void seen(uint32_t fam, const dc_nm1_t *h, uint32_t in) { if (lay) { looked++; if (in != want) { bad++; printf("second layer: answer %x, its mesh's is %x\n", in, want); } } }
int gs_pvr_vu_run(uint32_t p, dc_strip_s_t *s, int n) { return 0; }
int gs_pvr_vu_state(const uint32_t *t) { return !lay && off ? -1 : 1; }
int gs_pvr_vu_room(uint32_t n) { return 0; }
void gs_pvr_vu_shut(void) { }
void gs_pvr_tp_flush(void) { }
int gs_pvr_vu_window(const uint32_t *t, float *r) { for (int i = 0; i < 4; i++) r[i] = S.nw[i]; r[4] = 0.01f; r[5] = 1.0f; return 1; }
int main(void) {
    static dc_vu1_t v; static uint32_t w[2][256] __attribute__((aligned(32))); const uint32_t fam = DC_STRIP_NC | DC_STRIP_LIT | DC_STRIP_TWO;
    dc_vu1_ta_on = 1; dc_vu1_cnew = 0; S.r = rk;
    static const uint32_t a[3] = { W_IN, W_DEEP, 0 };         /* (W_OUT: the first layer returns by itself) */
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) for (off = 0; off < 2; off++) {
        dc_nm1_t *h[2] = { (dc_nm1_t *)w[0], (dc_nm1_t *)w[1] }; const int o = off;
        for (int m = 0; m < 2; m++) {
            h[m]->nb = 1; h[m]->nv = 4; h[m]->fmt = DC_NM1_LIT; h[m]->grid[0] = (float)a[m ? j : i];
            ((dc_nnmesh_pk_t *)dc_nm1_batches(h[m]))->ns = 4u << 26;
            off = m ? o : 0; want = a[m ? j : i]; v.tpc = 36;
            static const uint32_t top[2] = { 0, 0x200 }; const uint32_t *p = w[m] + 100;
            if (dc_strip_run(&v, fam, h[m], dc_nm1_batches(h[m]), 1, &p, top) != 1) { printf("not drawn\n"); return 2; }
        }
        off = o;
    }
    printf("two_undrawn: second layers %d, whole() asked %d, wrong %d\n", looked, asked, bad);
    return bad || looked != 36;
}
C
mkdir -p $T/dc $T/sh4zam; : > $T/dc/pvr.h; : > $T/sh4zam/shz_mem.h
{ echo '#include <stdint.h>'; echo 'typedef void *pvr_ptr_t;'; cat src/pvr/pvr_ta.h $T/s.c | grep -o '\bPVR_[A-Z0-9_]*' | sort -u | grep -v '^PVR_TA_H' | awk '{ print "#ifndef " $1 "\n#define " $1 " " NR "\n#endif" }'; } > $T/kos.h   # any values
cat > $T/dc_sqrun.h <<'E'
#define DC_SQ_MIN ~0u
#define DC_SQ_MAX 128u
typedef void dc_sqloop_t();
dc_sqloop_t dc_strip_fq, dc_strip_nq, dc_strip_hq;
#define dc_sq_run(...) 0
E
gcc -O1 -w -fpermissive -include $T/kos.h -DDC_VU_SH4 -ffp-contract=off -I$T -Isrc/platform -Isrc -Isrc/pvr $T/t.c -Wl,--unresolved-symbols=ignore-all -no-pie -lm -o $T/t
$T/t && echo "TWO_UNDRAWN PASS" || { echo "TWO_UNDRAWN FAIL"; exit 1; }
