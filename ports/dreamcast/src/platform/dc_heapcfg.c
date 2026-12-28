/* Game heap configuration fitter (docs/MEMORY_HEAPS.md).
 *
 * The original func_000D61D0(cfg) lays the 12 game heaps out in the main block (base/size at gp-0x52F4/-0x52F0)
 * from the rodata size table 0x753F90 -> 12 x s32 per config, with no bounds check. PS2 configs need 0.3-10.7 MiB
 * of fixed heaps; the DC block is much smaller, so the original walks past the block end and heaps 10/11 get
 * garbage descriptors (new -> 1). This wrapper (ld --wrap=func_000D61D0) scales the fixed sizes of the selected
 * config so they fit the actual block, leaving TEMP (heap 11, the default `new` heap) a remainder, then runs the
 * ORIGINAL function unchanged. Sizes are data only; allocation logic is untouched. Proportional scaling keeps the
 * original ratios; it is a stopgap until code-size reduction frees RAM (sizes logged so they can be tuned). */
#include <kos.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#define HEAP_BLOCK_BASE 0x00872C7Cu   /* gp-0x52F4 */
#define HEAP_BLOCK_SIZE 0x00872C80u   /* gp-0x52F0 */
#define HEAP_CFG_TABLE  0x00753F90u   /* 12 pointers -> s32[12] */
#define HEAP_DESC       0x00877280u   /* 12 x 0x30 descriptors, +4 = size */
#define NHEAP 12
#define NCFG  12
#define STATIC_FLOOR 0x3A0000
#define W32(a) (*(volatile uint32_t *)(uintptr_t)(a))

/* Code-address words on the caller's stack, innermost first (up to 24 of the next 512 words): .text [0x8c010000,
 * _etext) and .cold (0x40000000 region), even (SH-4 return addresses). Resolve with tools/audit/bad_stack.py. */
static void __attribute__((noinline)) dc_code_stack_scan(const char *tag) {
    uintptr_t sp; int n = 0;   /* _etext: KOS arch header */
    __asm__ volatile("mov r15, %0" : "=r"(sp));
    printf("%s", tag);
    for (const uint32_t *w = (const uint32_t *)(sp & ~3u); w < (const uint32_t *)(sp & ~3u) + 512 && n < 24; w++)
        if (((*w >= 0x8c010000u && *w < (uint32_t)(uintptr_t)&_etext) || (*w >= 0x40000000u && *w < 0x41000000u))
            && (*w & 1) == 0) { printf(" %08lx", (unsigned long)*w); n++; }
    printf("\n");
}
/* DEV (32 MiB emulator RAM only, never on a retail 16 MiB console): heaps that are still EMPTY when the boot exhausts
 * TEMP in config 1 (PLAYER, PARTICLE, AREA1-3: 4.4 MiB unused at the failure point, docs/MEMORY_FIT.md section 3) get
 * DEV_K of their fitted size, so TEMP has room and the boot can be followed past the budget blocker while cold-code
 * paging (src/mem) is integrated. Logged as "DEV". Sizes are data only; the original allocator is unchanged. */
/* OFF by default: heaps 0-10 must keep their PS2 positions across config switches. Measured (b6, 2026-12-08): a STATIC
 * object (0xD3BAD8, func_000FD190 / CO_000FE1A0 dtor) still holds an array allocated in config-0 TEMP_SMALL (0xFE9096);
 * after the switch to config 1 the original code runs __destroy_new_array (0x539630) on it. With the PS2 layout that
 * address is inside the still-empty AREA1, so the stale header survives; shrinking PLAYER/PARTICLE/AREA1 moved live
 * TEMP_SMALL over it -> dtor call through a garbage pointer. Only TEMP (the last heap) may differ from PS2.
 * make DEVHEAP=1 re-enables the scaling for experiments only. */
#define DEV_K 0.25f
#ifdef DC_DEVHEAP
static int dev_ram32(void) { return _arch_mem_top > 0x8D000000u; }   /* KOS: 0x8E000000 with 32 MiB */
#else
static int dev_ram32(void) { return 0; }
#endif

extern uint32_t __real_func_000D61D0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                     float, float, float, float, float, float, float, float);

static int32_t orig[NCFG][NHEAP];
static int saved;
static const char *const names[NHEAP] = {"HSM", "STATIC", "MESSAGE", "PLAYER", "CSD", "PARTICLE",
                                         "AREA1", "AREA2", "AREA3", "AREA4", "TEMP_SMALL", "TEMP"};

static int32_t *cfg_row(uint32_t cfg) { return (int32_t *)(uintptr_t)W32(HEAP_CFG_TABLE + cfg * 4); }

static void fit(uint32_t cfg) {
    int32_t *row = cfg_row(cfg), *row0 = cfg_row(0);
    int32_t block = (int32_t)W32(HEAP_BLOCK_SIZE);
    int32_t fixed = 0, scal = 0, keep = 0;
    int i;
    /* sizes of entries that cannot change: persistent heaps (cfg != 0) and F entries (= config 0, already fitted) */
    for (i = 0; i < NHEAP; i++) {
        int32_t v = orig[cfg][i];
        if (v == -2) continue;
        if (v == -1) { int32_t s = i < 2 ? (int32_t)W32(HEAP_DESC + i * 0x30 + 4) : row0[i]; keep += s; fixed += s; continue; }
        fixed += v;
        if (v > 0x400) scal += v; else keep += v;
    }
    memcpy(row, orig[cfg], sizeof orig[cfg]);
    int dev = cfg != 0 && dev_ram32();
    if (fixed + 0x100000 <= block && !dev) {   /* original sizes fit with >= 1 MiB TEMP remainder: no change */
        printf("DC heapcfg %u: block 0x%X fixed 0x%X (original sizes), TEMP ~0x%X\n", (unsigned)cfg, (unsigned)block,
               (unsigned)fixed, (unsigned)(block - fixed));
        return;
    }
    /* STATIC (persistent boot resources) gets its MEASURED boot demand first: 1.38 MiB of resources + the CRI
     * player work areas (AIX 0xB0388, 2 x ADX 0x581E4, ADX 0x18124 = ADXPlayer/AIXPlayer_vfunc01) = ~0x2F0000
     * incl. block headers; floor 0x320000 (serial log 2026-12-07). Then the other heaps scale into the rest. */
    int32_t stat = 0;
    if (orig[cfg][1] > 0x400 && !dev) {
        stat = orig[cfg][1] < STATIC_FLOOR ? orig[cfg][1] : STATIC_FLOOR;
        scal -= orig[cfg][1]; keep += stat;
    }
    int32_t rem = block - keep;
    int32_t reserve = rem / 4 > 0x40000 ? rem / 4 : 0x40000;   /* TEMP remainder kept for un-pushed `new` */
    int32_t avail = rem - reserve;
    if (fixed <= block - reserve && !stat && !dev) return;
    if (avail < 0) avail = 0;
    float k = scal > 0 ? (float)avail / (float)scal : 0.0f;
    if (k > 1.0f || (dev && fixed + 0x100000 <= block)) k = 1.0f;   /* DEV: original sizes, only the empty heaps shrink */
    int32_t nf = keep;
    if (stat) row[1] = stat;
    for (i = 0; i < NHEAP; i++) {
        int32_t v = orig[cfg][i];
        if (v <= 0x400 || (i == 1 && stat)) continue;
        float kk = k;
        if (dev && (i == 3 || i == 5 || i == 6 || i == 7 || i == 8)) kk *= DEV_K;
        int32_t n = (int32_t)((float)v * kk) & ~0xFF;
        if (n < 0x400) n = 0x400;
        row[i] = n; nf += n;
    }
    printf("DC heapcfg %u: block 0x%X fixed 0x%X -> 0x%X (x%.3f%s), TEMP ~0x%X\n",
           (unsigned)cfg, (unsigned)block, (unsigned)fixed, (unsigned)nf, (double)k,
           dev ? ", DEV RAM32: PLAYER/PARTICLE/AREA1-3 x0.25" : "", (unsigned)(block - nf));
}

#ifdef DC_HEAPLOG
/* Game heap owner log, HEAPLOG=1 dev builds only (Makefile: -DDC_HEAPLOG on this object, func_000D54F0 wrapped). Input of
 * tests/mem/heapws.py, which joins it with src/mem's per-page restore lines to name the allocations on the pages that
 * cycle through zram. Heap_Alloc and operator delete (func_000D54F0) keep a table of live allocations; the first
 * event after each HL_MS period prints a dump (numbers hex):
 *   HL P <period> <ms> <live> <live KiB> <lost>         period header; lost = events not recorded (table full, busy)
 *   HL O <idx> <heap> <ra0> <ra1>                        new owner: heap id on top of the game's heap stack, Heap_Alloc's
 *                                                        caller, next code word up the stack (requester behind thunks)
 *   HL F <addr> ...                                      frees of allocations already printed with HL A
 *   HL A <addr>,<size>,<owner> ...                       allocations alive at the period end, printed once (a load
 *                                                        burst spreads over a few periods: see HL_BUDGET)
 *   HL S <owner>,<count>,<bytes>,<page>.<page>...[+] ... allocations made and freed within the period, per owner
 *                                                        (64 KiB pages va >> 16, at most HL_SPG, '+' = more)
 *   HL R <cfg> <base>,<size> x12                         heap config applied: heaps 2-11 restart empty
 * Not an event stream: the serial runs at 115200 baud (11.5 KB/s, shared with PROF and anon lines), so a long-lived
 * allocation costs one HL A entry (~18 B) and churn one HL S entry per owner and period. Cost: ~286 KiB .bss (4.5 fewer
 * ANON frames); serial only, the game's allocator is unchanged.
 * A dump runs in the game thread that makes the first event after HL_MS (the EE token holder) and stops after
 * HL_BUDGET bytes: half of dc_dbgio's 8 KiB ring, so it never waits for the line (dc_scif_write_buffer busy-polls when
 * the ring is full, and a 25 KB dump froze the game for ~2 s per period during loads). What is left (owners, frees,
 * live allocations, churn) goes out with the next dumps; the period timer restarts after the dump. */
#define HL_BITS 15
#define HL_N    (1u << HL_BITS)  /* live allocations tracked: a DR stage holds ~16k (g55: 16,149 in a 16k table at
                                  * 99% load, 9,362 events lost, late owners misread as free); <= 50% load here */
#define HL_NO   1024u            /* owners (10 bits of hl_ent.s) */
#define HL_NS   256u             /* owners with churn per period */
#define HL_SPG  6
#define HL_NF   1024u            /* frees of printed allocations per period */
#define HL_BUDGET 4096u          /* bytes per dump (plus at most one line): half the 8 KiB dc_dbgio ring */
#define HL_MS   2000u            /* = the anon window period (src/mem) */
/* a: address | 1 used | 2 printed (Heap_Alloc results are 4-aligned); s: owner << 22 | words (size + 3) >> 2 */
typedef struct { uint32_t a, s; } hl_ent;
typedef struct { uint16_t owner, npg; uint32_t n, bytes; uint16_t pg[HL_SPG]; } hl_churn;
static hl_ent hl_tab[HL_N];
static uint32_t hl_own[HL_NO][3], hl_nown, hl_own_printed;
static uint16_t hl_oh[2 * HL_NO];                           /* owner hash: index + 1 */
static hl_churn hl_ch[HL_NS];
static uint32_t hl_nch, hl_fr[HL_NF], hl_nfr, hl_live, hl_live_bytes, hl_period;
static volatile uint32_t hl_lost;
static uint64_t hl_t0;
static mutex_t hl_mx = MUTEX_INITIALIZER;

#define HL_SIZE(e) (((e)->s & 0x3FFFFFu) << 2)
#define HL_OWN(e)  ((e)->s >> 22)
static inline uint32_t hl_slot(uint32_t a) { return ((a >> 2) * 2654435761u) >> (32 - HL_BITS); }
static uint32_t hl_owner(uint32_t heap, uint32_t ra0, uint32_t ra1) {
    uint32_t h = (ra0 ^ (ra1 * 31u) ^ (heap << 27)) * 2654435761u >> 16;
    for (uint32_t i = 0; i < 2 * HL_NO; i++) {
        uint16_t *s = &hl_oh[(h + i) & (2 * HL_NO - 1)];
        if (!*s) {
            if (hl_nown == HL_NO) return HL_NO - 1;         /* full: the last owner collects the rest */
            hl_own[hl_nown][0] = heap; hl_own[hl_nown][1] = ra0; hl_own[hl_nown][2] = ra1; *s = (uint16_t)++hl_nown;
            return hl_nown - 1;
        }
        uint32_t *o = hl_own[*s - 1];
        if (o[0] == heap && o[1] == ra0 && o[2] == ra1) return *s - 1u;
    }
    return HL_NO - 1;
}
static void hl_churn_add(uint32_t owner, uint32_t addr, uint32_t size) {
    hl_churn *c = 0;
    for (uint32_t i = 0; i < hl_nch; i++) if (hl_ch[i].owner == owner) { c = &hl_ch[i]; break; }
    if (!c) {
        if (hl_nch == HL_NS) c = &hl_ch[HL_NS - 1];     /* full: the last slot collects the rest */
        else { c = &hl_ch[hl_nch++]; memset(c, 0, sizeof *c); c->owner = (uint16_t)owner; }
    }
    c->n++; c->bytes += size;
    for (uint32_t p = addr >> 16, e = (addr + (size ? size - 1 : 0)) >> 16; p <= e; p++) {
        int k = 0;
        while (k < c->npg && k < HL_SPG && c->pg[k] != p) k++;
        if (k < c->npg && k < HL_SPG) continue;          /* page already listed */
        if (c->npg < HL_SPG) c->pg[c->npg] = (uint16_t)p;
        if (c->npg <= HL_SPG) c->npg++;                  /* npg > HL_SPG: more pages than listed */
    }
}
static void hl_retire(hl_ent *e) {                          /* e leaves the table through a free */
    if (e->a & 2) { if (hl_nfr < HL_NF) hl_fr[hl_nfr++] = e->a & ~3u; else hl_lost++; }
    else hl_churn_add(HL_OWN(e), e->a & ~3u, HL_SIZE(e));
    hl_live--; hl_live_bytes -= HL_SIZE(e);
}
static void hl_del_at(uint32_t i) {                         /* linear probing: backward-shift deletion */
    hl_tab[i].a = 0;
    for (uint32_t j = i;;) {
        j = (j + 1) & (HL_N - 1);
        if (!(hl_tab[j].a & 1)) return;
        uint32_t k = hl_slot(hl_tab[j].a & ~3u);         /* j's home slot: the hole i lies in [k, j) -> move back */
        if (((j - k) & (HL_N - 1)) >= ((j - i) & (HL_N - 1))) { hl_tab[i] = hl_tab[j]; hl_tab[j].a = 0; i = j; }
    }
}
static void hl_put(uint32_t addr, uint32_t size, uint32_t owner) {
    if ((addr & 3) || size >= 0x1000000u) { hl_lost++; return; }
    for (uint32_t i = 0, h = hl_slot(addr); i < 64; i++) {
        hl_ent *e = &hl_tab[(h + i) & (HL_N - 1)];
        if ((e->a & 1) && (e->a & ~3u) != addr) continue;
        if (e->a & 1) hl_retire(e);                      /* same address live again: its free was not seen */
        e->a = addr | 1; e->s = owner << 22 | (size + 3) >> 2;
        hl_live++; hl_live_bytes += size;
        return;
    }
    hl_lost++;                                           /* probe too long: table too full */
}
static void hl_free(uint32_t addr) {
    for (uint32_t i = 0, h = hl_slot(addr); i < HL_N; i++) {
        uint32_t s = (h + i) & (HL_N - 1);
        if (!(hl_tab[s].a & 1)) return;                  /* untracked (wiped heap, lost) */
        if ((hl_tab[s].a & ~3u) != addr) continue;
        hl_retire(&hl_tab[s]);
        hl_del_at(s);
        return;
    }
}
static void hl_dump(uint64_t now) {
    char line[256];
    int n = 0, len = 0;
    uint32_t out = (uint32_t)printf("HL P %lx %lx %lx %lx %lx\n", (unsigned long)hl_period, (unsigned long)now,
                                    (unsigned long)hl_live, (unsigned long)(hl_live_bytes >> 10), (unsigned long)hl_lost);
    for (; hl_own_printed < hl_nown && out < HL_BUDGET; hl_own_printed++)
        out += (uint32_t)printf("HL O %lx %lx %08lx %08lx\n", (unsigned long)hl_own_printed, (unsigned long)hl_own[hl_own_printed][0],
                                (unsigned long)hl_own[hl_own_printed][1], (unsigned long)hl_own[hl_own_printed][2]);
    {
        uint32_t i = 0;
        for (; i < hl_nfr && (len || out < HL_BUDGET); i++) {   /* a started line is finished */
            len += snprintf(line + len, sizeof line - len, " %lx", (unsigned long)hl_fr[i]);
            if (len > 110 || i + 1 == hl_nfr) { out += (uint32_t)printf("HL F%s\n", line); len = 0; }
        }
        memmove(hl_fr, hl_fr + i, (hl_nfr - i) * sizeof *hl_fr);   /* the rest: next dump */
        hl_nfr -= i;
    }
    for (uint32_t i = 0; i < HL_N && (n || out < HL_BUDGET); i++) {   /* unprinted live allocations: next dumps */
        hl_ent *e = &hl_tab[i];
        if ((e->a & 3) != 1) continue;
        e->a |= 2;
        len += snprintf(line + len, sizeof line - len, " %lx,%lx,%lx", (unsigned long)(e->a & ~3u),
                        (unsigned long)HL_SIZE(e), (unsigned long)HL_OWN(e));
        if (++n == 6) { out += (uint32_t)printf("HL A%s\n", line); n = len = 0; }
    }
    if (n) out += (uint32_t)printf("HL A%s\n", line);
    len = 0;
    {
        uint32_t i = 0;
        for (; i < hl_nch && (len || out < HL_BUDGET); i++) {
            hl_churn *c = &hl_ch[i];
            len += snprintf(line + len, sizeof line - len, " %x,%x,%lx,", c->owner, (unsigned)c->n, (unsigned long)c->bytes);
            for (int k = 0; k < c->npg && k < HL_SPG; k++) len += snprintf(line + len, sizeof line - len, k ? ".%x" : "%x", c->pg[k]);
            if (c->npg > HL_SPG) line[len++] = '+', line[len] = 0;
            if (len > 110 || i + 1 == hl_nch) { out += (uint32_t)printf("HL S%s\n", line); len = 0; }
        }
        memmove(hl_ch, hl_ch + i, (hl_nch - i) * sizeof *hl_ch);   /* the rest joins the next period's churn */
        hl_nch -= i;
    }
    hl_period++;
}
static int hl_lock(void) {                                  /* never blocks a game thread: a busy log drops the event (and a
                                                             * dump fits the dbgio ring: HL_BUDGET) */
    if (irq_inside_int() || mutex_trylock(&hl_mx)) { hl_lost++; return 0; }
    return 1;
}
static void hl_unlock(void) {
    uint64_t now = timer_ms_gettime64();
    if (!hl_t0) hl_t0 = now;
    if (now - hl_t0 >= HL_MS) { hl_dump(now); hl_t0 = timer_ms_gettime64(); }   /* period restarts after the dump */
    mutex_unlock(&hl_mx);
}
void dc_heaplog_free(uint32_t p) {                          /* operator delete; DIAG builds call it from their wrap */
    if (!p || !hl_lock()) return;
    hl_free(p);
    hl_unlock();
}
static void hl_cfg(uint32_t cfg) {                          /* after the original config apply: heaps 2-11 are empty */
    uint32_t lo = W32(HEAP_DESC), hi = W32(HEAP_DESC + 0x30) + W32(HEAP_DESC + 0x30 + 4);
    char line[256];
    int len;
    if (!hl_lock()) return;
    for (uint32_t i = 0; i < HL_N;) {                    /* drop heaps 2-11 (no frees come for them) */
        uint32_t a = hl_tab[i].a & ~3u;
        if ((hl_tab[i].a & 1) && (a < lo || a >= hi)) { hl_live--; hl_live_bytes -= HL_SIZE(&hl_tab[i]); hl_del_at(i); continue; }
        i++;
    }
    len = snprintf(line, sizeof line, "HL R %lx", (unsigned long)cfg);
    for (int k = 0; k < NHEAP; k++)
        len += snprintf(line + len, sizeof line - len, " %lx,%lx", (unsigned long)W32(HEAP_DESC + k * 0x30),
                        (unsigned long)W32(HEAP_DESC + k * 0x30 + 4));
    printf("%s\n", line);
    mutex_unlock(&hl_mx);
}
/* sp: the Heap_Alloc wrap's stack pointer. Above it lie the wrap's saved return address (ra0) and then the caller's
 * frame; its first SH-4 code word ([0x8c010000, _etext) or .cold 0x40000000, even) is taken as ra1 (game data holds
 * PS2 addresses, never SH-4 code addresses; cf. dc_code_stack_scan). */
static void __attribute__((noinline)) hl_alloc(uint32_t r, uint32_t size, uint32_t heap, uint32_t ra0, uintptr_t sp) {
    const uint32_t *w = (const uint32_t *)(sp & ~(uintptr_t)3), *e = w + 256;
    uint32_t ra1 = 0;
    if (!r || !hl_lock()) return;
    while (w < e && *w != ra0) w++;
    for (; w < e; w++)
        if (*w != ra0 && !(*w & 1) && ((*w >= 0x8c010000u && *w < (uint32_t)(uintptr_t)&_etext) ||
                                       (*w >= 0x40000000u && *w < 0x41000000u))) { ra1 = *w; break; }
    hl_put(r, size, hl_owner(heap, ra0, ra1));
    hl_unlock();
}
#ifndef DC_DIAG
extern void __real_func_000D54F0(void *);
void __wrap_func_000D54F0(void *p) {                        /* operator delete (DIAG builds: dc_diag_cd.c) */
    dc_heaplog_free((uint32_t)(uintptr_t)p);
    __real_func_000D54F0(p);
}
#endif
#endif

uint32_t __wrap_func_000D61D0(uint32_t cfg, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1,
                              uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16,
                              float f17, float f18, float f19) {
    if (!saved) {
        for (int c = 0; c < NCFG; c++) memcpy(orig[c], cfg_row(c), sizeof orig[c]);
        saved = 1;
    }
    if (cfg < NCFG) fit(cfg);
    extern void dc_heaprel_switch(uint32_t cfg) __attribute__((weak));
    if (dc_heaprel_switch) dc_heaprel_switch(cfg);   /* ANON frames of the old layout's free pages (src/mem/dc_heaprel.c) */
    uint32_t r = __real_func_000D61D0(cfg, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    extern void dc_heapshadow_reset(void) __attribute__((weak));
    if (dc_heapshadow_reset) dc_heapshadow_reset();   /* free-list shadows of the old layout (src/mem/dc_heapshadow.c) */
    extern void dc_csdmemo_freed(uint32_t lo, uint32_t hi) __attribute__((weak));
    if (dc_csdmemo_freed) dc_csdmemo_freed(0, 0xFFFFFFFFu);   /* CSD lookups into the old layout (src/mem/dc_csdmemo.c) */
    uint32_t base = W32(HEAP_BLOCK_BASE), end = base + W32(HEAP_BLOCK_SIZE);
    for (int i = 0; i < NHEAP; i++) {
        uint32_t b = W32(HEAP_DESC + i * 0x30), s = W32(HEAP_DESC + i * 0x30 + 4);
        int bad = b < base || b + s > end || (int32_t)s < 0;
        if (bad || cfg == 0) printf("DC heap %-10s 0x%08X +0x%06X%s\n", names[i], (unsigned)b, (unsigned)s, bad ? "  OUT OF BLOCK" : "");
    }
#ifdef DC_HEAPLOG
    hl_cfg(cfg);
#endif
    return r;
}

/* ld --wrap=Heap_Alloc: the original allocator returns 0 when a game heap is exhausted and NO original caller
 * checks it (e.g. FileIoSyncManager ctor memsets 0x1580 bytes at the result). On PS2 the heaps were sized so this
 * never happens; on DC a failure must stop with the heap named, never continue into memory corruption. */
#include "dc_heaptake.h"   /* the allocator's front end itself, native */
uint32_t __wrap_Heap_Alloc(uint32_t size, int b, int c, int d) {
    uint8_t idx = *(volatile uint8_t *)0x00872C98u, h = *(volatile uint8_t *)(uintptr_t)(0x00872C90u + idx);
#ifdef DC_DIAG
    static uint32_t last[NHEAP][8], hist[16][3], hn;
    uint32_t prev5 = W32(HEAP_DESC + 1 * 0x30 + 5 * 4);
#endif
    uint32_t r = heap_take(size);
#ifdef DC_HEAPLOG
    { uintptr_t sp; __asm__ volatile("mov r15, %0" : "=r"(sp));
      hl_alloc(r, size, h, (uint32_t)(uintptr_t)__builtin_return_address(0), sp); }
#endif
#ifdef DC_DIAG
    if (h == 1) { hist[hn & 15][0] = size; hist[hn & 15][1] = r; hist[hn & 15][2] = (uint32_t)__builtin_return_address(0); hn++; }
    if (h == 1 && !r) {   /* DIAG: free-list block at failure + recent STATIC allocations */
        for (uint32_t a = (prev5 - 0x100) & ~15u; a < prev5 + 0x40; a += 16)
            printf("DIAG %08X: %08X %08X %08X %08X\n", (unsigned)a, (unsigned)W32(a), (unsigned)W32(a + 4), (unsigned)W32(a + 8), (unsigned)W32(a + 12));
        for (uint32_t k = hn - 16; k != hn; k++)
            printf("DIAG alloc 0x%X -> %08X ra %08X\n", (unsigned)hist[k & 15][0], (unsigned)hist[k & 15][1], (unsigned)hist[k & 15][2]);
    }
    {   /* DIAG: report descriptor word changes of STATIC (heap 1) */
        for (int j = 0; j < 8; j++) {
            uint32_t v = W32(HEAP_DESC + 1 * 0x30 + j * 4);
            if (v != last[1][j]) { printf("DIAG STATIC desc[%d] %08X -> %08X (alloc 0x%X heap %u -> %08X caller %p)\n", j, (unsigned)last[1][j], (unsigned)v, (unsigned)size, h, (unsigned)r, __builtin_return_address(0)); last[1][j] = v; }
        }
    }
#endif
    uint32_t base = W32(HEAP_BLOCK_BASE), end = base + W32(HEAP_BLOCK_SIZE);
    if (size >= 0x10000 && r)   /* demand log for heap sizing (docs/MEMORY_HEAPS.md) */
        printf("HEAP_ALLOC %s 0x%X -> 0x%08X (caller %p)\n", h < NHEAP ? names[h] : "?", (unsigned)size, (unsigned)r,
               __builtin_return_address(0));
    if (!r || r < base || r + size > end) {
        uint32_t hb = W32(HEAP_DESC + h * 0x30), hs = W32(HEAP_DESC + h * 0x30 + 4);
        printf("HEAP_ALLOC BAD: size 0x%X b %d -> 0x%08X; stack[%u]=%u (%s) desc base 0x%08X size 0x%X; caller %p\n",
               (unsigned)size, b, (unsigned)r, idx, h, h < NHEAP ? names[h] : "?", (unsigned)hb, (unsigned)hs,
               __builtin_return_address(0));
        for (int i = 0; i < 12; i++) printf(" %08X", (unsigned)W32(HEAP_DESC + h * 0x30 + i * 4));
        printf("\n");
        dc_code_stack_scan("HEAP_ALLOC BAD stack:");   /* names the requester behind tail-called operator new thunks */
        for (int k = 0; k < NHEAP; k++) {
            printf("  heap %-10s", names[k]);
            for (int j = 0; j < 8; j++) printf(" %08X", (unsigned)W32(HEAP_DESC + k * 0x30 + j * 4));
            printf("\n");
        }
        printf("HEAP EXHAUSTED: game heap %s cannot satisfy 0x%X bytes (DC heap budget, docs/MEMORY_HEAPS.md)\n",
               h < NHEAP ? names[h] : "?", (unsigned)size);
        extern void dc_trace_dump(void); dc_trace_dump();
        arch_exit();
    }
    return r;
}
/* operator new 0xD6BD0 / 0xD6BE0 (size alone; b is not used but in the message above) and the allocator under its address */
uint32_t __wrap_func_000D6BD0(uint32_t, int, int, int) __attribute__((alias("__wrap_Heap_Alloc")));
uint32_t __wrap_func_000D6BE0(uint32_t, int, int, int) __attribute__((alias("__wrap_Heap_Alloc")));
uint32_t __wrap_func_000D6550(uint32_t, int, int, int) __attribute__((alias("__wrap_Heap_Alloc")));

/* Game termination (src/game/sdk_map.txt; docs/ABI_AUDIT.md section 22). The PS2 game ends only through EE newlib
 * abort() 0x0067B560 (raise(SIGABRT) 0x680FD0 -> _raise_r -> _kill_r 0x681058 -> _kill 0x658A38 -> Exit; then
 * _exit(1) 0xD0218) and the kernel Exit wrapper 0x00662B58 (0x662A98 -> 0x661F00 -> InitTLB 0x661F40 (mtc0, a PS2
 * TLB reset), then syscall 4 Exit). 185 game functions call abort(), almost all after fprintf(stderr) of an MSL
 * range/length error (e.g. basic_string out_of_range 0x7A6AC0) whose text the DC build does not show. Translated,
 * these paths reach the InitTLB mtc0 trap and hide the requester. Here they print the caller and the stack
 * code words (tools/audit/bad_stack.py) and halt, like the PS2 (which never returns from Exit). */
/* fprintf 0x0067D008 (EE newlib, translated; ld --wrap): 318 of the 319 abort() call sites print their MSL message
 * (e.g. "vector::at index out of range", 0x7C3180) to stderr with it first. The DC build has no PS2 stderr, so the
 * message of the last stderr / stdout call is kept for dc_game_abort. Only the pointer is stored; the format is
 * printed unformatted (it is a constant string in the PS2 data window). PS2 _impure_ptr at 0x0077F760:
 * reent + 8 = stdout, + 0xC = stderr. */
static uint32_t g_last_msg, g_last_stream;
extern uint32_t __real_func_0067D008(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                     float, float, float, float, float, float, float, float);
uint32_t __wrap_func_0067D008(uint32_t fp, uint32_t fmt, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1,
                              uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16,
                              float f17, float f18, float f19) {
    uint32_t re = W32(0x0077F760u);
    if (re && (fp == W32(re + 0xC) || fp == W32(re + 8))) { g_last_msg = fmt; g_last_stream = fp == W32(re + 0xC) ? 2 : 1; }
    return __real_func_0067D008(fp, fmt, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
static void dc_print_last_msg(void) {
    if (!g_last_msg) return;
    const char *s = (const char *)(uintptr_t)g_last_msg; char buf[121]; int i = 0;
    for (; i < 120 && s[i] && s[i] != '\n'; i++) buf[i] = (s[i] >= 0x20 && s[i] < 0x7F) ? s[i] : '?';
    buf[i] = 0;
    printf("GAME: last %s message (fprintf 0x67D008, fmt at 0x%08lX): \"%s\"\n", g_last_stream == 2 ? "stderr" : "stdout",
           (unsigned long)g_last_msg, buf);
}
void dc_game_abort(void) {
    printf("GAME: abort() called; caller %p\n", __builtin_return_address(0));
    dc_print_last_msg();
    dc_code_stack_scan("GAME: abort stack:");
    extern void dc_trace_dump(void); dc_trace_dump();
    arch_exit();
}
void dc_game_exit(int status) {
    printf("GAME: Exit(%d) called; caller %p\n", status, __builtin_return_address(0));
    dc_print_last_msg();
    dc_code_stack_scan("GAME: exit stack:");
    extern void dc_trace_dump(void); dc_trace_dump();
    arch_exit();
}
