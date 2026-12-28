#!/bin/bash
# tests/vu1/skin_all.sh [dc_strip.c]: host test of dc_strip.c's skin_all, the loop over the runs of a skinned mesh, with runs that stand for skin_run / skin_two:
# each may end with `again` set or not after any number of batches, 0 too.  A run that took nothing must end the loop (it was asked again for ever: 1,400 vertices and a refusal);
# the counts, the record pointer and the culling must be those of a plain loop.
set -e
cd "$(dirname "$0")/../.."
S=${1:-src/platform/dc_strip.c}; T=$(mktemp -d); trap 'rm -r "${T:?}"' EXIT
{ cat <<'C'
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define NI static __attribute__((noinline))
#define DC_STRIP_ENV 0x10u
#define DC_STRIP_TWO 0x100u
#define PVR_CULLING_SMALL 1
typedef struct { int x; } dc_vu1_t; typedef struct { int x; } dc_nm1_ev_t;
static struct { uint32_t cull; } R; static struct { __typeof__(R) *r; } S = { &R }; static int again; static uint32_t closed, small, uv_on, flt;
static const uint32_t dc_vu1_ta_sopen = 1; static void gs_pvr_vu_shut(void) { closed++; } static void gs_pvr_vu_cull(uint32_t m) { small += m == PVR_CULLING_SMALL; }
static uint32_t gs_pvr_vu_uv16(float s, float t) { flt += s > 1e30f && t == 0; return 0; }
static uint32_t plan[64][2], calls, bad, uvs, any; static const uint32_t *ns0; static const dc_nm1_ev_t *r0;
static uint32_t skin_run(dc_vu1_t *v, uint32_t fam, const uint32_t *ns, uint32_t nb, uint32_t set, const dc_nm1_ev_t *r) {
    (void)v; (void)fam; (void)set;
    uint32_t e = 0; for (const uint32_t *p = ns0; p < ns; p++) e += *p >> 26;
    bad += r != r0 + e || again;
    const uint32_t k = calls++ & 63, n = plan[k][0] < nb ? plan[k][0] : nb;
    uv_on = calls * 2654435761u >> 31; uvs += uv_on; any += uv_on | (S.r->cull != PVR_CULLING_SMALL);
    again = (int)plan[k][1]; return n;
}
#define skin_two skin_run
C
sed -n '/^NI uint32_t skin_all(/,/^}/p' $S
cat <<'C'
int main(void) {
    static uint32_t ns[40]; static dc_nm1_ev_t rec[40 * 26]; dc_vu1_t v = { 0 };
    alarm(5); srand(1); ns0 = ns; r0 = rec;
    for (int t = 0; t < 20000; t++) {
        const uint32_t nb = 1 + (uint32_t)rand() % 40; uint32_t want = 0, wc = 0;
        for (uint32_t i = 0; i < nb; i++) ns[i] = (3u + (uint32_t)rand() % 24) << 26;
        for (int i = 0; i < 64; i++) { plan[i][0] = (uint32_t)rand() % 9; plan[i][1] = rand() % 4 != 0; }
        do { const uint32_t n = plan[wc][0] < nb - want ? plan[wc][0] : nb - want; want += n; wc++; if (!n) break; } while (plan[wc - 1][1] && want < nb);
        S.r->cull = (uint32_t)rand() % 2 + 1; calls = closed = small = flt = uvs = any = 0;
        const uint32_t c = skin_all(&v, t & 1 ? DC_STRIP_ENV : 0, ns, nb, 0, rec), k = any;
        bad += c != want || calls != wc || closed != k || small != k || flt != uvs || uv_on;
    }
    printf("skin_all: %s\n", bad ? "FAIL" : "PASS"); return bad != 0;
}
C
} > $T/t.c
gcc -O1 -w -o $T/t $T/t.c
$T/t || { echo "skin_all: FAIL (rc $?; 142: it never ended)"; exit 1; }
