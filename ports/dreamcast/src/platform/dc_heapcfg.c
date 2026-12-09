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
    uint32_t base = W32(HEAP_BLOCK_BASE), end = base + W32(HEAP_BLOCK_SIZE);
    for (int i = 0; i < NHEAP; i++) {
        uint32_t b = W32(HEAP_DESC + i * 0x30), s = W32(HEAP_DESC + i * 0x30 + 4);
        int bad = b < base || b + s > end || (int32_t)s < 0;
        if (bad || cfg == 0) printf("DC heap %-10s 0x%08X +0x%06X%s\n", names[i], (unsigned)b, (unsigned)s, bad ? "  OUT OF BLOCK" : "");
    }
    return r;
}

/* ld --wrap=Heap_Alloc: the original allocator returns 0 when a game heap is exhausted and NO original caller
 * checks it (e.g. FileIoSyncManager ctor memsets 0x1580 bytes at the result). On PS2 the heaps were sized so this
 * never happens; on DC a failure must stop with the heap named, never continue into memory corruption. */
extern uint32_t __real_Heap_Alloc(uint32_t size, int b, int c, int d);
uint32_t __wrap_Heap_Alloc(uint32_t size, int b, int c, int d) {
    uint8_t idx = *(volatile uint8_t *)0x00872C98u, h = *(volatile uint8_t *)(uintptr_t)(0x00872C90u + idx);
#ifdef DC_DIAG
    static uint32_t last[NHEAP][8], hist[16][3], hn;
    uint32_t prev5 = W32(HEAP_DESC + 1 * 0x30 + 5 * 4);
#endif
    uint32_t r = __real_Heap_Alloc(size, b, c, d);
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
