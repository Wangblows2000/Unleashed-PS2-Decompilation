/* gs_pvr_vu_run_open against the one of another commit (RO_OLD: its text, the function renamed old_open), on tests/sh4/sh4run.c (no emulator): random states, rows, records, lists at a
 * chunk's end, clips and depth steps; what both leave in the lists, in cur, fk, scn, vb, the hot blocks, k and s must be the same.  tests/pvr/runopen_eq.sh */
#include "gs_pvr.c"
void old_open(dc_vu1_ta_t *const k, dc_strip_s_t *const s);
#include RO_OLD
extern int printf(const char *, ...);
__typeof__(dc_vu1_ta_sopen) dc_vu1_ta_sopen; __typeof__(dc_vu1n_fb_gen) dc_vu1n_fb_gen;    /* (dc_vu1_native.c's) */
#ifndef CASES
#define CASES 10000
#endif
static uint32_t rr = 0x1234567u;
static uint32_t rn(uint32_t n) { rr ^= rr << 13; rr ^= rr >> 17; rr ^= rr << 5; return rr % n; }
static float rf(float a) { return ((float)(int32_t)(rn(2000001)) - 1000000.0f) * 1e-6f * a; }
static dc_vu1_ta_t K_ __attribute__((aligned(32))); static dc_strip_s_t S_ __attribute__((aligned(32)));
static dc_rows_t R_[3]; static dc_tp_t Q_ __attribute__((aligned(32)));
static void fns0(void) {} static void fns1(void) {}
static struct { void *p; uint32_t n; } A[16]; static uint32_t na;
static uint8_t s0[24 * 1024] __attribute__((aligned(32))), s1[24 * 1024] __attribute__((aligned(32)));
static void cp(void *d, const void *s, uint32_t n) { uint32_t *a = d; const uint32_t *b = s; for (n /= 4; n--;) *a++ = *b++; }
static void reg(void *p, uint32_t n) { A[na].p = p; A[na++].n = n; }
static uint32_t save(uint8_t *o) { uint8_t *const o0 = o; for (uint32_t i = 0; i < na; i++) { cp(o, A[i].p, A[i].n); o += A[i].n; } return (uint32_t)(o - o0); }
static void back(const uint8_t *o) { for (uint32_t i = 0; i < na; i++) { cp(A[i].p, o, A[i].n); o += A[i].n; } }
static uint32_t cnt[8], ins[2];
static uint32_t insn(void) { register uint32_t r0 __asm__("r0"); __asm__ volatile("trapa #2" : "=z"(r0) : : "memory"); return r0; }
int main(void) {
    reg(&cur, sizeof cur); reg(&fk, sizeof fk); reg(&vb, sizeof vb); reg(&gs_pvr_hot, sizeof gs_pvr_hot); reg(&ta_hot, sizeof ta_hot); reg(scn, 2 * sizeof scn[0]);
    reg(&K_, sizeof K_); reg(&S_, sizeof S_); reg(ta_chunk, 3 * sizeof ta_chunk[0]); reg(ta_whole, TA_NCHUNKS); reg(&gs_pvr_vu_fgen, 4); reg(&dc_vu1_ta_sopen, 4); reg(&dc_vu1n_fb_gen, 4);
    reg(ta_pool, 0);                                                         /* (its bytes: set below) */
    uint32_t sz = 0; for (uint32_t i = 0; i < na; i++) sz += A[i].n;
    if (sz + 2 * 32 * 16 > sizeof s0) { printf("RUNOPEN: %u bytes of state\n", sz); return 1; }
    static uint32_t e0[2][8 * 16] __attribute__((aligned(32)));
    uint32_t bad = 0;
    for (uint32_t n = 0; n < CASES; n++) {
        const int l = (int)rn(3);
        uint32_t *w = (uint32_t *)&cur; for (uint32_t i = 0; i < sizeof cur / 4; i++) w[i] = rn(0x40000000u) << 2 ^ rn(0x40000000u);
        w = (uint32_t *)&K_; for (uint32_t i = 0; i < sizeof K_ / 4; i++) w[i] = 0x11110000u + i;
        w = (uint32_t *)&S_; for (uint32_t i = 0; i < sizeof S_ / 4; i++) w[i] = 0x3E000000u + i;
        cur.list = l; cur.clip_en = rn(3) == 0; cur.cr = 1 + rn(2); cur.reads = rn(4) ? 0 : 1 + rn(3); cur.textured = rn(4) != 0; cur.avmin = rn(3) ? 0 : rn(128); cur.serial = 1 + rn(3);
        cur.hdr.cmd = (cur.hdr.cmd & ~(PVR_TA_CMD_TXRENABLE | 5)) | (rn(4) ? PVR_TA_CMD_TXRENABLE : 0) | (rn(3) ? 4 : 0);
        float *f = (float *)&fk; for (int i = 0; i < 13; i++) f[i] = rf(4.0f);
        fk.kx = 1.0f + rf(0.5f); fk.ky = 1.0f + rf(0.5f); fk.fogmask = rn(2) ? 0 : 0xFF000000u; fk.rgbor = rn(2) ? 0 : 0x00FFFFFFu; fk.mode = rn(3); fk.geo = rn(8);
        fk.alut = rn(3) == 0 ? c8lut : rn(2) ? alut_p : alut_k[rn(3)]; zc.ok = (int)rn(2);
        for (int j = 0; j < 3; j++) { f = (float *)&R_[j]; for (uint32_t i = 0; i < sizeof R_[0] / 4; i++) f[i] = rf(j == 1 ? 3000.0f : 2.0f); R_[j].orth = rn(12) == 0; R_[j].cull = (uint8_t)(rn(5) ? PVR_CULLING_SMALL : 2 + rn(2));
            if (rn(6)) *(uint32_t *)&R_[j].xu = *(uint32_t *)&R_[j].xv = rn(2) << 31; }
        const dc_rows_t *const r = S_.r = &R_[rn(3)]; S_.mr = rn(3) ? NULL : r; S_.um = rn(2) ? 3e38f : rf(1.0f) + 1.0f; S_.vm = rf(1.0f) + 1.0f;
        S_.fns[0] = (__typeof__(S_.fn))fns0; S_.fns[1] = (__typeof__(S_.fn))fns1;
        cur_scn = (int)rn(2); scn_t *const sn = &scn[cur_scn]; for (int j = 0; j < 2; j++) { scn[j].src = (int8_t)((int)rn(3) - 1); scn[j].reads = 0; scn[j].self = scn[j].tr_seen = scn[j].pt_seen = 0; }
        sn->cm[l] = (uint8_t)rn(3); sn->cr[l] = 1 + rn(2); sn->fl[0] = rn(2) ? r->fa : rf(1.0f); sn->fl[1] = rn(2) ? r->fb : rn(2) ? 0.0f : rf(1.0f);
        gs_pvr_uv_next = rn(2); rs_z = rn(5) ? 1.0f : 0.25f + 0.001f * (float)rn(700); S_.zf = rn(3) ? rs_z : 0.5f; S_.zi = 1.0f / S_.zf; strm_done = 0; rs_n = 0;
        ta_lim = 30; ta_used = 3; ta_free = 0x3FFFFFF8u; dirty = 0;
        for (int j = 0; j < 3; j++) { const uint32_t c = rn(3) ? rn(TA_CHUNK) : TA_CHUNK - rn(7); ta_chunk[j][0] = (uint16_t)j; ta_we[j] = (uint32_t *)ta_pool + 8 * TA_CHUNK * (j + 1); ta_wp[j] = (uint32_t *)ta_pool + 8 * (TA_CHUNK * j + c); ta_cnt[j] = c; ta_less[j] = 40 * c; }
        lserial[l] = rn(3) ? cur.serial | (rn(2) ? TAB_SER : 0) | (rn(4) ? 0 : UV_SER) : 7;
        const uint32_t kept = rn(2);
        if (kept) { w = (uint32_t *)&Q_; const uint32_t *h = (const uint32_t *)&cur.hdr; for (int i = 0; i < 8; i++) Q_.hdr[i] = h[i]; Q_.ua = rf(3.0f); Q_.ub = rf(3.0f); Q_.va = rf(3.0f); Q_.vb = rf(3.0f); Q_.fogmask = fk.fogmask; Q_.rgbor = fk.rgbor; Q_.alut = fk.alut; Q_.mode = 2; }
        {   static dc_tp_t t;                            /* a record of the state (tp_get), word by word */
            tp_get(&t);
            const uint32_t *h = (const uint32_t *)&cur.hdr, *q = t.hdr, *g = (const uint32_t *)&fk.ua, *v = (const uint32_t *)&t.ua; uint32_t x = 0;
            for (int i = 0; i < 8; i++) x |= q[i] ^ h[i];
            for (int i = 0; i < 4; i++) x |= v[i] ^ g[i];
            x |= (t.fogmask ^ fk.fogmask) | (t.rgbor ^ fk.rgbor) | (t.alut != fk.alut) | (t.mode ^ fk.mode) | (t.rz != rs_z) | (t.list ^ (uint32_t)cur.list) | (t.serial ^ cur.serial) | (t.textured ^ (uint32_t)cur.textured) | (t.avmin ^ cur.avmin);
            if (x && bad++ < 5) printf("case %u: record %x\n", n, x);
        }
        tp_go = kept ? &Q_ : NULL;
        uint32_t *const d0 = ta_wp[l]; const uint32_t room = ta_room(l), a = room < 16 ? room : 16;      /* what it may write: to the chunk's end, then the next free one (3) */
        A[na - 1].p = d0; A[na - 1].n = 32 * a;
        uint32_t *const c3 = (uint32_t *)ta_pool + 8 * TA_CHUNK * 3; for (uint32_t i = 0; i < 8 * 16; i++) c3[i] = 0x5A5A0000u + i; for (uint32_t i = 0; i < 8 * a; i++) d0[i] = 0xA5A50000u + i;
        const uint32_t z = save(s0);
        uint32_t t = insn(); old_open(&K_, &S_); ins[0] += insn() - t; save(s1); cp(e0[0], c3, sizeof e0[0]);
        cnt[0] += kept; cnt[1] += ta_wp[l] != d0; cnt[2] += ta_used != 3; cnt[3] += S_.u16 != 0; cnt[4] += (gs_pvr_vu_fgen & 7) == 4; cnt[5] += rs_z != 1.0f; cnt[6] += S_.at != NULL;
        back(s0); for (uint32_t i = 0; i < 8 * 16; i++) c3[i] = 0x5A5A0000u + i;
        t = insn(); gs_pvr_vu_run_open(&K_, &S_); ins[1] += insn() - t; save(s0); cp(e0[1], c3, sizeof e0[0]);
        uint32_t b = 0; const uint32_t *x = (const uint32_t *)s0, *y = (const uint32_t *)s1; while (b < z / 4 && x[b] == y[b]) b++;
        uint32_t c = 0; while (c < 8 * 16 && e0[0][c] == e0[1][c]) c++;
        if (b < z / 4 || c < 8 * 16) { if (bad++ < 5) { uint32_t o = 4 * b, j = 0; while (j < na && o >= A[j].n) o -= A[j++].n; printf("case %u: block %u byte %u: %x %x; new chunk word %u\n", n, j, o, x[b], y[b], c); } }
    }
    printf("instructions a call: %u, %u before\n", ins[1] / CASES, ins[0] / CASES);
    printf("RUNOPEN: %u cases, kept %u, entries written %u, new chunk %u, 16-bit uv %u, table fog or uv16 %u, depth step %u, alpha table %u; bad %u\n", (unsigned)CASES, cnt[0], cnt[1], cnt[2], cnt[3], cnt[4], cnt[5], cnt[6], bad);
    return 0;
}
