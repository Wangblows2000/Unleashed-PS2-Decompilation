/* The CRI middleware of SLUS_218.46 (its MIPS code, interpreted by ee.h on its own data at its own addresses) with the port's
 * native sides: src/aica/cri_adxt_dc.c (streams), src/platform/dc_rna.c (IOP side), src/platform/dc_critick.c. EE threads
 * switch by priority as on the EE (a woken higher thread runs until it sleeps); vblanks come between frames and at chosen
 * instructions inside a call. libc, kernel, sceCd and SIF calls are the hooks below. Included by states.c and sessions.c.
 * Built with -DSLUS -DRNA_SRC -DADXT_SRC -DCRITICK_SRC (test_critick.sh). */
#define _GNU_SOURCE
#include "ee.h"
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdarg.h>
static int verbose; static long fields;
static char *tr; static size_t trn, trc; static int tr_on = 1;
static void T(const char *f, ...) { if (!tr_on) return; if (trn + 400 > trc) tr = realloc(tr, trc = trc * 2 + 65536); va_list a; va_start(a, f); int k = sprintf(tr + trn, "%ld ", fields); k += vsprintf(tr + trn + k, f, a); va_end(a); if (verbose) fwrite(tr + trn, 1, k, stdout); trn += k; }
/* ---- natives under test ---- */
#define printf(...) (verbose > 1 ? printf(__VA_ARGS__) : 0)
#include RNA_SRC
#undef W32
static struct { int on; u32 rate; uint64_t t0; double pos; } chn[64];
void aica_sd_init(void) {} int aica_stream_alloc(void) { for (int i = 48; i < 64; i++) if (!chn[i].on) { chn[i].on = 1; T("alloc %d\n", i); return i; } return -1; }
void aica_stream_free(int c) { chn[c].on = 0; T("free %d\n", c); }
void aica_stream_start(int c, uint32_t a, uint32_t ns, uint32_t rate, uint32_t v, int p, int m) { chn[c].rate = rate; chn[c].pos = 0; T("start %d %x %x %u %u %d %d\n", c, a, ns, rate, v, p, m); }
void aica_stream_go(uint64_t m) { for (int i = 0; i < 64; i++) if (m >> i & 1) chn[i].on = 2; T("go %llx\n", (unsigned long long)m); }
static u32 pcm_h; void aica_xfer(uint32_t a, const void *s, uint32_t n) { const uint8_t *b = s; pcm_h = 0; for (u32 i = 0; i < n; i++) pcm_h = pcm_h * 31 + b[i]; T("pcm %x %x %x\n", a, n, pcm_h); }
void aica_stream_update(int c, uint32_t rate, uint32_t v, int p, int m) { chn[c].rate = rate; T("upd %d %u %u %d %d\n", c, rate, v, p, m); }
void aica_stream_stop(int c) { chn[c].on = 1; T("stop %d\n", c); }
uint32_t aica_chan_pos(int c) { return (u32)chn[c].pos & 0x1fff; }
int snd_init(void) { return 0; } static u32 aram = 0x11000; uint32_t snd_mem_malloc(size_t n) { u32 a = aram; aram += n; return a; } void snd_mem_free(uint32_t a) {} uint32_t snd_mem_available(void) { return 1 << 20; }
void snd_sh4_to_aica(void *p, uint32_t n) {} void snd_sh4_to_aica_start(void) {} void snd_sh4_to_aica_stop(void) {} uint16_t snd_get_pos(unsigned c) { return 0; } int snd_sfx_chn_alloc(void) { return 0; } void snd_sfx_chn_free(int c) {} void spu_memload(uintptr_t t, void *f, size_t n) {}
uint64_t timer_ms_gettime64(void) { return fields * 1000 / 60; } uint64_t timer_us_gettime64(void) { return fields * 16683; }
#include ADXT_SRC
#undef printf
kthread_t *thd_create_ex(const kthread_attr_t *a, void *(*f)(void *), void *x) { return (kthread_t *)1; }
kthread_t *dc_thd_create_guarded(const kthread_attr_t *a, void *(*f)(void *), void *x) { return (kthread_t *)1; }
int cond_wait(condvar_t *c, mutex_t *m) { for (int i = 0; i < NSLOT; i++) service(&g_slot[i]); return 0; }
struct aica_ast { ast_read_fn rd; void *ctx; long len, played; int go, pause, loop; ast_hdr_t h; };
aica_ast_stats_t aica_ast_stats;
static int g_ast_len = 600;
aica_ast_t *aica_ast_open(ast_read_fn rd, void *ctx) { aica_ast_t *p = calloc(1, sizeof *p); p->len = g_ast_len; T("ast open\n"); return p; }
void aica_ast_prepare(aica_ast_t *p, uint32_t n) {} void aica_ast_go(aica_ast_t *p) { p->go = 1; T("ast go\n"); }
void aica_ast_pause(aica_ast_t *p, int s) { p->pause = s; T("ast pause %d\n", s); } void aica_ast_set_loop(aica_ast_t *p, int o) { p->loop = o; T("ast loop %d\n", o); }
void aica_ast_set_db(aica_ast_t *p, int d) { T("ast db %d\n", d); } void aica_ast_set_layer_db(aica_ast_t *p, int l, int d) { T("ast ldb %d %d\n", l, d); } void aica_ast_set_mono(aica_ast_t *p, int o) { T("ast mono %d\n", o); }
int aica_ast_poll(aica_ast_t *p) { if (p->go && !p->pause) p->played++; return p->loop || p->played < p->len; } int aica_ast_src_done(aica_ast_t *p) { return !p->loop && p->played > p->len - 60; }
void aica_ast_close(aica_ast_t *p) { T("ast close\n"); free(p); }
static int g_miss;                      /* next opened file is no AST1: original decoder */
struct ADXF_OBJ { int miss; }; ADXF ADXF_Open(const char *n, void *a) { if (!strncmp(n, "NOFILE", 6)) return NULL; ADXF f = calloc(1, sizeof *f); f->miss = !strncmp(n, "ORIG", 4); return f; }
ADXF ADXF_OpenAfs(int32_t p, int32_t f) { ADXF x = calloc(1, sizeof *x); return x; } void ADXF_Close(ADXF f) { free(f); }
int32_t ADXF_Seek(ADXF f, int32_t p, int32_t t) { return p; } int32_t ADXF_GetFsizeSct(ADXF f) { return 300; }
int32_t ADXF_DcReadSync(ADXF f, int32_t n, void *b) { memset(b, 0, n * 2048); memcpy(b, f->miss ? "\x80\0\0\0" : "AST1", 4); return n; }
/* ---- EE kernel ---- */
enum { S_RUN = 1, S_READY = 2, S_WAIT = 4, S_SUSP = 8, S_WSUSP = 12, S_DORM = 16 };
static struct { int st, prio, wake; u32 pc, func, stk, ssz; ee_t c; } th[16]; static int nth = 1, cur = 1, inint;
static long nsys, nsw;
static void resched(void);
static void sys(int n) {
    int neg = n < 0; if (neg) n = -n; nsys++;
    u32 a0 = (u32)E.r[4], a1 = (u32)E.r[5]; int id = a0 ? (int)a0 : cur; u32 r = 0;
    switch (n) {
    case 0x20: { u32 *p = P(a0); r = ++nth; th[r].st = S_DORM; th[r].prio = p[5]; th[r].func = p[1]; th[r].stk = p[2]; th[r].ssz = p[3]; th[r].c.r[29] = SX(p[2] + p[3] - 64); th[r].c.r[28] = SX(p[4]); break; }
    case 0x22: th[id].st = S_READY; th[id].pc = th[id].func; th[id].c.r[4] = SX(a1); th[id].c.r[31] = EE_RET; r = id; E.r[2] = SX(r); resched(); return;
    case 0x29: case 0x2A: r = th[id].prio; th[id].prio = a1; E.r[2] = SX(r); if (!neg) resched(); return;
    case 0x2F: r = cur; break;
    case 0x30: case 0x31: r = th[id].st; if (id == cur && !inint) r = S_RUN; if (a1) { memset(P(a1), 0, 48); ((u32 *)P(a1))[0] = r; ((u32 *)P(a1))[2] = th[id].stk; ((u32 *)P(a1))[3] = th[id].ssz; ((u32 *)P(a1))[6] = th[id].prio; } break;
    case 0x32: r = cur; if (th[cur].wake) { th[cur].wake--; break; } E.r[2] = SX(r); th[cur].st = S_WAIT; ee_yield = 1; return;
    case 0x33: case 0x34: if (id == cur && !inint) { r = -1; break; } r = id; if (th[id].st == S_WAIT) th[id].st = S_READY; else if (th[id].st == S_WSUSP) th[id].st = S_SUSP; else th[id].wake++; E.r[2] = SX(r); if (!neg) resched(); return;
    case 0x37: case 0x38: if (id == cur) { r = -1; break; } r = id; if (th[id].st == S_READY) th[id].st = S_SUSP; else if (th[id].st == S_WAIT) th[id].st = S_WSUSP; else r = -1; break;
    case 0x39: case 0x3A: r = id; if (th[id].st == S_SUSP) th[id].st = S_READY; else if (th[id].st == S_WSUSP) th[id].st = S_WAIT; else r = -1; E.r[2] = SX(r); if (!neg) resched(); return;
    case 0x23: case 0x24: th[cur].st = S_DORM; ee_yield = 1; return;     /* exit: a thread asked to end */
    case 0x64: case 0x68: break;
    default: fprintf(stderr, "syscall %x\n", n); exit(4); }
    E.r[2] = SX(r);
}
static int depth;
static void run(int t) {      /* until it sleeps */
    int c = cur; ee_t s = E; int y = ee_yield; ee_yield = 0; if (th[c].st == S_RUN) th[c].st = S_READY; int was = c;
    if (++depth > 12) { fprintf(stderr, "depth\n"); exit(5); }
    nsw += 2; cur = t; th[t].st = S_RUN; E = th[t].c; ee_go(th[t].pc);
    if (th[t].st != S_WAIT && th[t].st != S_WSUSP && th[t].st != S_DORM) { fprintf(stderr, "thread %d ended st %d\n", t, th[t].st); exit(5); }
    th[t].c = E; th[t].pc = ee_pc; depth--;
    E = s; cur = was; if (th[was].st == S_READY) th[was].st = S_RUN; ee_yield = y;
}
static int active[16];         /* on the run() stack: not restartable here */
static void resched(void) {
    if (inint) return;
    for (;;) { int b = 0, p = (th[cur].st & (S_WAIT | S_SUSP)) ? 1000 : th[cur].prio; for (int i = 1; i <= nth; i++) if (i != cur && th[i].st == S_READY && !active[i] && th[i].prio < p) p = th[i].prio, b = i;
        if (!b) return; int c = cur; active[c]++; run(b); active[c]--; }
}
/* ---- hooks ---- */
static void ret(u32 v) { E.r[2] = SX(v); }
#define A(i) ((u32)E.r[4 + (i)])
static void h_memset(void) { memset(P(A(0)), A(1), A(2)); ret(A(0)); } static void h_memcpy(void) { memmove(P(A(0)), P(A(1)), A(2)); ret(A(0)); }
static void h_memcmp(void) { ret(memcmp(P(A(0)), P(A(1)), A(2))); } static void h_strlen(void) { ret(strlen(P(A(0)))); } static void h_strcmp(void) { ret(strcmp(P(A(0)), P(A(1)))); }
static void h_strncmp(void) { ret(strncmp(P(A(0)), P(A(1)), A(2))); } static void h_strcpy(void) { strcpy(P(A(0)), P(A(1))); ret(A(0)); } static void h_strncpy(void) { strncpy(P(A(0)), P(A(1)), A(2)); ret(A(0)); } static void h_strncat(void) { strncat(P(A(0)), P(A(1)), A(2)); ret(A(0)); }
static void h_strcat(void) { strcat(P(A(0)), P(A(1))); ret(A(0)); }
static void h_zero(void) { ret(0); } static int eie = 1; static void h_di(void) { ret(eie); eie = 0; } static void h_ei(void) { ret(!eie); eie = 1; } static void h_inintr(void) { ret(inint); } static void h_print(void) { if (verbose) printf("EE print %s (%x %x)\n", (char *)P(A(0)), A(1), A(2)); ret(0); }
static void h_err(void) { T("CRI error %s\n", (char *)P(A(0))); ret(0); }
static void h_bind(void) { *(u32 *)P(A(0) + 0x24) = 1; ret(0); }
static void h_rpc(void) { u32 s[64], r[64] = { 0 }; memset(s, 0, sizeof s); memcpy(s, P(A(3)), (u32)E.r[8] & 255); T("rpc %x %x %x\n", A(1), s[0], ((u32)E.r[8] & 255) >= 8 ? s[1] : 0); dc_rna_rpc(A(1), s, (u32)E.r[8], r, (u32)E.r[10]); if ((u32)E.r[10]) memcpy(P((u32)E.r[9]), r, (u32)E.r[10]); ret(0); }
static u32 iop = 0x100000; static void h_iopalloc(void) { ret(iop); iop += (A(0) + 255) & ~255u; }
/* sceCd: ORIG.ADX = the ADX a test put at 0x1500000, ORIG.AIX = the start of a real AIX file (environment AIX), other names
 * are not on the disc; a read takes two fields; now and then an error */
static long cdend; static u32 cdrd, cderr_every, cderr;
#define AIX_AT 0x2000000u
#define AIX_N  0x300000u
static int have_aix(void) { static int st = -1; if (st < 0) { const char *f = getenv("AIX"); FILE *x = f && *f ? fopen(f, "rb") : NULL; st = x && fread(P(AIX_AT), 1, AIX_N, x) == AIX_N; if (x) fclose(x); } return st; }
static void h_cdsearch(void) {
    const char *n = P(A(1)); T("cd search %s\n", n); int k = strstr(n, "ORIG.ADX") ? 1 : strstr(n, "ORIG.AIX") && have_aix() ? 2 : 0;
    if (k) { *(u32 *)P(A(0)) = k == 1 ? 1000 : 100000; *(u32 *)P(A(0) + 4) = k == 1 ? 0x24000 : AIX_N; } ret(k != 0); }
static void h_cdread(void) {
    T("cd read %x %x\n", A(0), A(1)); u32 l = A(0), n = A(1) * 2048;
    if (l >= 100000 && (l - 100000) * 2048 + n <= AIX_N) memcpy(P(A(2)), P(AIX_AT + (l - 100000) * 2048), n);
    else if (l >= 1000 && l < 100000 && n < 0x100000) memcpy(P(A(2)), P(0x1500000 + (l - 1000) * 2048), n);
    cderr = cderr_every && ++cdrd % cderr_every == 0 ? 0x30 : 0; cdend = fields + 2; ret(1); }
static void h_cdsync(void) { ret(fields < cdend); } static void h_cderr(void) { ret(cderr); } static void h_cdstat(void) { ret(0xA); } static void h_cdready(void) { ret(2); } static void h_one(void) { ret(1); }
static void h_dmastat(void) { ret(-1); } static long ndma, nempty; static void h_setdma(void) { static u32 id; ndma++; if (!*(u32 *)P(*(u32 *)P(A(0)))) nempty++; if (!dc_rna_setdma(P(A(0)), A(1))) T("dma to nobody %x\n", ((u32 *)P(A(0)))[1]); ret(1); }

#define WRAPS(X) X(006AE8C8) X(006AE668) X(006AB8B8) X(006AB9A8) X(006AD6E8) X(006AD750) X(006AC710) X(006AB278) X(006B1360) X(006B13D0) X(006B16B8) X(006B17A0) X(006B1E90) X(006B2CD0) X(006B2E70) X(006B0F48) X(006A4168) X(006B09C0)
static u32 real(u32 pc, u32 a0, u32 a1, u32 a2, u32 a3) { ee_bypass = pc; return ee_call(pc, a0, a1, a2, a3); }
static u32 hoststr(u32);
#define W1(n) U __real_func_##n(SIG) { return real(0x##n, a0, 0x##n == 0x6AE8C8 || 0x##n == 0x6B1360 ? hoststr(a1) : a1, a2, a3); } static void hk_##n(void) { ret(__wrap_func_##n(A(0), A(1), A(2), A(3), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)); }
WRAPS(W1)
static u32 hoststr(u32 a) { char l; if ((u32)(a - (u32)(uintptr_t)&l) >= 8192 && a >= 0x700000u && a < 0x4000000u) return a; strcpy((char *)0x15F0000, (char *)(((uintptr_t)&l & ~0xffffffffull) | a)); return 0x15F0000; }   /* a name on the shim's (64-bit) stack, close above this frame */

static long nquiet, nticks, nskipsrv, nsrv;
#define KARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
uint32_t __real_func_006A61B8(KARGS) { nquiet--; return real(0x6A61B8, a0, a1, a2, a3); }
uint32_t __real_func_006A6310(KARGS) { nskipsrv--; return real(0x6A6310, a0, a1, a2, a3); }
uint32_t func_006A4AF8(KARGS) { return ee_call(0x6A4AF8, a0, a1, a2, a3); }
uint32_t dc_ps2k_thread_call(int n, uint32_t a0, uint32_t a1) { u64 s4 = E.r[4], s5 = E.r[5], s2 = E.r[2]; E.r[4] = SX(a0); E.r[5] = SX(a1); sys(-(int)n); u32 r = (u32)E.r[2]; E.r[4] = s4; E.r[5] = s5; E.r[2] = s2; return r; }
uint32_t dc_ps2k_ee_refer(uint32_t id, uint32_t st) { return dc_ps2k_thread_call(0x31, id, st); }
static u32 uc; static u32 usercb(KARGS) { return ee_call(uc, a0, a1, a2, a3); }
void *mips_resolve_w(uint32_t a, uint32_t h1, uint32_t h2, uint32_t h3) { uc = a; return usercb; }
#define CRI_FN(n) 0x##n##u
#undef W
#undef S8
#undef U16
#undef U
#undef B8
#undef PASS
#undef ARGS
#undef WAIT
#undef A
/* create functions of the handle tables: dc_critick.c notes that slots may have been taken. NOHOOK=1 leaves them all out (control) */
#define CREATES(X) X(006AAE38) X(006A7298) X(006C0430) X(006B88E0) X(006B8D78) X(006C46B8) X(006B0C70) X(006B3738) X(006B4F18) X(006B9850) X(006A8E60)
#include CRITICK_SRC
#define C1(n) uint32_t __real_func_##n(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { return real(0x##n, a0, a1, a2, a3); } \
    static void hc_##n(void) { ret(__wrap_func_##n((u32)E.r[4], (u32)E.r[5], (u32)E.r[6], (u32)E.r[7])); }
CREATES(C1)
/* every store that takes a slot falls inside a create function: any vblank then finds the note; ntook: per table */
static int slot(u32 h, int t) { return t == T_DEV ? *(u32 *)P(h) != 0 : *(int8_t *)P(h) == 1; }
static long ntook[T_N]; static u32 tk_h; static int tk_t, tk_in;
static void took(void) { if (tk_h && slot(tk_h, tk_t)) { ntook[tk_t]++; if (!tk_in) { fprintf(stderr, "table %d slot %x taken outside a create function\n", tk_t, tk_h); exit(7); } } tk_h = 0; }
static void onslot(u32 a, u32 n) {     /* before or after the store: judged at the next one */
    took(); a &= 0x1fffffff; if (a < 0x780000 || a >= 0x8BA0B0) return;
    for (int t = 0; t < T_N; t++) { u32 o = a - tab[t].base; if (o < (u32)tab[t].stride * tab[t].n && o % tab[t].stride == 0) { if (!slot(a, t)) tk_h = a, tk_t = t, tk_in = making; return; } }
}
/* a slot in use has its bit, or the next tick looks again */
static void marked(void) {
    took();
    if (making_stale) return;
    for (int t = 0; t < T_N; t++) for (u32 i = 0; i < tab[t].n; i++) { u32 h = tab[t].base + i * tab[t].stride;
        if (slot(h, t) && !(used[t] >> i & 1)) { fprintf(stderr, "table %d slot %u in use without its bit\n", t, i); exit(7); } }
}
#define A(i) ((u32)E.r[4 + (i)])
static void hk_waker(void) { marked(); nticks++; nquiet++; ret(__wrap_func_006A61B8(A(0), A(1), A(2), A(3), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)); }
static void hk_wakesrv(void) { nsrv++; nskipsrv++; ret(__wrap_func_006A6310(A(0), A(1), A(2), A(3), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)); }
static int mode;   /* 0: the original vblank waker, 1: src/platform/dc_critick.c */
static void loadelf(const char *f) {
    int fd = open(f, O_RDONLY); static uint8_t *e; long n = lseek(fd, 0, SEEK_END); e = malloc(n); pread(fd, e, n, 0); close(fd);
    ee_text = calloc(1, EE_T1 - EE_T0);
    if (mmap((void *)0x700000, 0x3900000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { perror("mmap"); exit(2); }
    u32 *p = (u32 *)(e + *(u32 *)(e + 28));
    for (u32 j = 0; j < p[4]; j++) { u32 a = p[2] + j; uint8_t b = e[p[1] + j]; if (a < EE_T1) ee_text[a - EE_T0] = b; else *(uint8_t *)P(a) = b; }
}
static void hooks(void) {
    struct { u32 a; ee_hook f; } h[] = { { 0x67ecc8, h_memset }, { 0x67eb10, h_memcpy }, { 0x67ea78, h_memcmp }, { 0x681af0, h_strlen }, { 0x681890, h_strcmp }, { 0x681dd8, h_strncmp }, { 0x6819d8, h_strcpy }, { 0x681f90, h_strncpy }, { 0x681c28, h_strncat }, { 0x6815d0, h_strcat },
        { 0x6624a0, h_di }, { 0x6624f0, h_ei }, { 0x658d30, h_inintr }, { 0x66fe70, h_cdsearch }, { 0x670db8, h_cdread }, { 0x670380, h_cdsync }, { 0x671068, h_cderr }, { 0x671100, h_cdstat }, { 0x6711b8, h_cdready }, { 0x670f98, h_one }, { 0x65af48, h_print }, { 0x65c150, h_bind }, { 0x65c330, h_rpc }, { 0x660720, h_iopalloc }, { 0x660888, h_zero }, { 0x658600, h_dmastat }, { 0x65b188, h_setdma }, { 0x658b58, h_zero }, { 0x658c98, h_zero }, { 0x6c4ad8, h_err }, { 0x69fca0, h_err },
        { 0x65c570, h_zero }, { 0x65c608, h_zero }, { 0x65ca20, h_zero }, { 0x67b548, h_zero }, { 0x67afc8, h_zero } };
    for (unsigned i = 0; i < sizeof h / sizeof *h; i++) ee_sethook(h[i].a, h[i].f);
#define W2(n) ee_sethook(0x##n, hk_##n);
    WRAPS(W2)
    if (mode) {
        const int no = getenv("NOHOOK") != NULL; ee_onstore = onslot;
#define C2(n) if (!no) ee_sethook(0x##n, hc_##n);
        CREATES(C2)
        ee_sethook(0x6A61B8, hk_waker); ee_sethook(0x6A6310, hk_wakesrv); }
}
static long inj_at = -1, mainsteps;      /* vblank inside a call, after that many main-thread steps */
static int noworker;                     /* 1: the vblank alone (the stream worker is another thread) */
static void vblank(void) {
    fields++; for (int i = 48; i < 64; i++) if (chn[i].on == 2) chn[i].pos += chn[i].rate / 60.0;
    inint = 1; ee_t s = E; long l = inj_at; inj_at = -1; ee_call(0x6a62e0, 0, 0, 0, 0); inj_at = l; E = s; inint = 0; resched();
    if (!noworker) for (int i = 0; i < NSLOT; i++) service(&g_slot[i]);
}
static void step(void) {
    if (cur != 1 || inint || !eie) return;
    if (inj_at >= 0 && --inj_at < 0) { inj_at = -1; vblank(); }
    if (++mainsteps > 100000) { mainsteps = 0; vblank(); }      /* a call that waits for the servers */
}
static u32 call(u32 f, u32 a, u32 b, u32 c, u32 d) { mainsteps = 0; return ee_call(f, a, b, c, d); }
static void waitvs(void) {     /* the game's frame wait */
    mainsteps = 0;
    ee_t s = E; E.r[31] = EE_RET; E.r[29] = SX((u32)E.r[29] - 0x100); u32 pc = 0x6a6440; int n = 0;
    for (;;) { ee_pc = 0; ee_go(pc); if (th[1].st != S_WAIT) break; resched(); pc = ee_pc;
        while (th[1].st == S_WAIT) { vblank(); if (++n > 5) { T("HANG in frame wait\n"); fprintf(stderr, "frame wait hangs\n"); exit(6); } } th[1].st = S_RUN; }
    E = s;
}
static void boot(void) {
    loadelf(SLUS); hooks(); ee_sys = sys; ee_step = step;
    th[1].st = S_RUN; th[1].prio = 24; E.r[29] = SX(0x3F00000);
    call(0x6aa810, 0, 0, 0, 0); call(0x6aa910, 0, 0, 0, 0); call(0x6a6978, 0, 0, 0, 0); call(0x6a3fb0, 0, 0, 0, 0); call(0x6b0910, 0, 0, 0, 0);
}
static u32 mkadx(u32 at, int nch, int nsmp, int loop) {    /* an ADX file in memory */
    uint8_t *p = P(at); u32 ho = 0x24 + 0x18 * (loop != 0); memset(p, 0, 64); u32 co = 0x4c; p[0] = 0x80; p[2] = co >> 8; p[3] = co; p[4] = 3; p[5] = 18; p[6] = 4; p[7] = nch; p[8] = 0; p[9] = 0; p[10] = 48000 >> 8; p[11] = 48000 & 255; p[12] = nsmp >> 24; p[13] = nsmp >> 16; p[14] = nsmp >> 8; p[15] = nsmp; p[16] = 500 >> 8; p[17] = 500 & 255; p[18] = 3; memcpy(p + co - 2, "(c)CRI", 6);
    u32 o = co + 4; for (int i = 0; i < (nsmp + 31) / 32 * nch; i++) { p[o] = 0; p[o + 1] = 8 + (i & 7); for (int k = 2; k < 18; k++) p[o + k] = (uint8_t)(i * 37 + k * 11); o += 18; } p[o] = 0x80; p[o + 1] = 1; p[o + 2] = 0; p[o + 3] = 14; o += 18; return o;
}
