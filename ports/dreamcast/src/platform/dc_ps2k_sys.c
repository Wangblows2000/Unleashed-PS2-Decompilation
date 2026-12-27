/* PS2 EE kernel: system services (cache, heap, SIF registers, memory size, OSD config, GS params, misc).
 * Syscall numbers/contracts: ps2sdk ee/kernel/include/{syscallnr.h,kernel.h,osd_config.h}, checked against the
 * wrapper stubs in SLUS_218.46 (0x657E40..0x6586D0). Negative numbers are "i" variants; behaviour is identical
 * here (no real interrupt context), so only |num| is switched on. */
#include "dc_ps2k.h"
#include <kos.h>
#include <kos/thread.h>
#include <arch/cache.h>
#include <arch/arch.h>
#include <stdio.h>
#include <string.h>

/* The whole operand cache written back and emptied: 0 into each of the 512 entries of its address array with A = 0 (not
 * associative: the write goes to the entry itself, no tag compare, so no look-up in the UTLB; an entry with U and V set is
 * written back first). Not KOS's arch_dcache_purge_all(): that one costs a 16 KiB line buffer in .bss, and the -Os form of
 * it and arch_dcache_wback_all() write with A = 1 (src/dma/dc_dma.c). */
void dc_dcache_purge_all(void) {
    volatile uint32_t *oca = (volatile uint32_t *)0xF4000000u;
    for (unsigned i = 512; i; i -= 4, oca += 32) { oca[0] = 0; oca[8] = 0; oca[16] = 0; oca[24] = 0; }
}
void dc_dcache_purge_range(uintptr_t start, size_t count) {
    if (count >= 39936) { dc_dcache_purge_all(); return; }   /* KOS's bound */
    for (uintptr_t a = start & ~31u; a < start + count; a += 32) __asm__ __volatile__("ocbp @%0" : : "r"(a) : "memory");
}

uint32_t ps2_cop0_status(void);   /* dc_ps2kernel.c */
uint32_t ps2_cop0_count(void);
uint32_t dc_psheap_end(void);     /* dc_psmem.c */

/* PS2 addresses used by the game are valid SH-4 addresses (PS2 data window / heap are mapped 1:1). */
#define P(a) ((void *)(uintptr_t)(a))

static void once(int *flag, const char *msg, uint32_t a, uint32_t b) {
    if (*flag) return;
    *flag = 1;
    printf("ps2k: %s (0x%x, 0x%x)\n", msg, (unsigned)a, (unsigned)b);
}

/* ---- OSD configuration (kept in "NVRAM"; PS2 values are lost at power-off too: Set* is RAM-only) ----
 * ConfigParam (u32): spdif=0 (enabled), screenType=0 (4:3), videoOutput=0 (RGB), japLanguage=1 (non-Japanese),
 * ps1drv=0, version=2 (OSD2 + extended languages), language=1 (English), timezone=0 (GMT). The game reads
 * language only when version != 0, falls back to japLanguage otherwise; Set may rewrite version (it forces 1).
 * Config2Param bytes: [0] format=0, [1] dst=0 | timeFormat=0 (24h) | dateFormat=1 (MMDDYYYY, NTSC-U),
 * [2] version=2, [3] language=1 (English). */
static uint32_t osd_cfg = (1u << 4) | (2u << 13) | (1u << 16);
static uint8_t  osd_cfg2[4] = { 0x00, 0x40, 0x02, 0x01 };

/* ---- GS CRT / H / V params (the DC video mode is configured by the port; values are only recorded) ---- */
static struct { int16_t interlace, mode, field; int set; } gs_crt;
static uint32_t gs_h[4];
static int32_t gs_v;

/* ---- software TLB image: EE TLB is 48 entries. The DC MMU is owned by dc_psmem (static maps), so game
 * TLB programming is recorded and read back but NOT installed. ---- */
typedef struct { uint32_t mask, hi, lo0, lo1; int valid; } tlb_ent;
static tlb_ent tlb[48];
static int tlb_next;

static int tlb_probe(uint32_t hi) {   /* match on VPN2 (hi bits 31..13) */
    for (int i = 0; i < 48; i++)
        if (tlb[i].valid && ((tlb[i].hi ^ hi) & ~(tlb[i].mask | 0x1FFFu)) == 0) return i;
    return -1;
}

/* ---- SIF / IOP: none on DC ---- */
static uint32_t sif_trid = 1;
/* sceSifSetDma's body (syscall 0x77; also the native DTX exchange, dc_cridtr.c): transfer id, 0 = failure. The sound IOP
 * side (DTR PCM rings, DTX packets) is native and synchronous: dc_rna.c */
void dc_rpc_pad_act(uint32_t src);   /* dc_rpc_pad.c: a motor command goes out at the next vblank */
uint32_t dc_ps2k_sif_setdma(const uint32_t *d, uint32_t n) {
    extern int dc_rna_setdma(const uint32_t *, uint32_t);
    static unsigned nlog;
    if (n == 0) return 0;
    dc_rpc_pad_act(d[0]);
    if (!dc_rna_setdma(d, n) && nlog++ < 8)
        printf("ps2k: sceSifSetDma(%u desc) src %08lx dest %08lx size %#lx: no IOP consumer, NOT delivered\n", (unsigned)n,
               (unsigned long)d[0], (unsigned long)d[1], (unsigned long)d[2]);
    uint32_t id = sif_trid++;
    if (!sif_trid) sif_trid = 1;
    return id;
}

/* Minimal EE-style kernel printf: up to 4 integer/pointer args (a1..a3, t0). Floats are not supported. */
static void kprint(uint32_t fmt, const uint32_t *args) {
    const char *f = P(fmt);
    int ai = 0;
    for (; *f; f++) {
        if (*f != '%') { putchar(*f); continue; }
        char spec[16]; int sl = 0;
        spec[sl++] = *f++;
        while (*f && sl < 12 && strchr("-+ #0123456789.l", *f)) spec[sl++] = *f++;
        char c = *f;
        if (!c) break;
        if (c == '%') { putchar('%'); continue; }
        uint32_t v = ai < 4 ? args[ai] : 0; ai++;
        spec[sl++] = c == 'p' ? 'x' : c; spec[sl] = 0;
        if (c == 's') printf(spec, v ? (const char *)P(v) : "(null)");
        else if (c == 'c' || c == 'd' || c == 'i' || c == 'u' || c == 'x' || c == 'X' || c == 'o' || c == 'p') {
            char *l = strchr(spec, 'l');
            if (l) memmove(l, l + 1, strlen(l));   /* 32-bit args: drop 'l' */
            printf(spec, v);
        }
    }
}

static int is_self_elf(const char *p) {
    for (; *p; p++)
        if (!strncasecmp(p, "SLUS_218.46", 11)) return 1;
    return 0;
}

static uint32_t sys_call(int n, int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, int *ok) {
    static int once_iop, once_syscall, once_entry, once_tlb, once_cop, once_deci;
    (void)t1;
    switch (n) {
    /* ---------------- reset / exit / exec ---------------- */
    case 0x01:     /* ResetEE(bitfield): reset DMAC/VU1/VIF1/GIF/VU0/VIF0/IPU. The units are owned by the
                    * emulation modules (dc_ps2hw/VU); not reachable from here. Logged, state is NOT reset. */
        printf("ps2k: ResetEE(0x%x) ignored (no EE hardware to reset)\n", (unsigned)a0);
        return 0;
    case 0x02:     /* SetGsCrt(interlace, pal_ntsc, field): DC video is set up by the port; record the request */
        gs_crt.interlace = (int16_t)a0; gs_crt.mode = (int16_t)a1; gs_crt.field = (int16_t)a2; gs_crt.set = 1;
        return 0;
    case 0x04:     /* KExit(code) / Exit */
        printf("ps2k: Exit(%d): game terminated\n", (int)a0);
        arch_exit();
    case 0x06: {   /* _LoadExecPS2(filename, argc, argv) */
        const char *fn = a0 ? (const char *)P(a0) : "";
        if (is_self_elf(fn)) { printf("ps2k: LoadExecPS2(%s): restarting game\n", fn); arch_reboot(); }
        printf("ps2k: LoadExecPS2(%s): cannot load another ELF on DC\n", fn);
        arch_exit();
    }
    case 0x07:     /* _ExecPS2(entry, gp, argc, argv) */
        printf("ps2k: ExecPS2(entry=0x%x): MIPS ELF execution impossible on DC\n", (unsigned)a0);
        arch_exit();
    case 0x7B:     /* _ExecOSD(argc, argv): PS2 browser */
        printf("ps2k: ExecOSD: no PS2 OSD on DC, halting\n");
        arch_exit();
    case 0x7D:     /* PSMode: switch EE to PS1 compatibility mode */
        printf("ps2k: PSMode: PS1 mode impossible on DC, halting\n");
        arch_exit();
    case 0x08:     /* num == -8 only: end of the game's entry trampoline (0x77D5B0: jalr a0; li v1,-8; syscall).
                    * The called function returned; the thread has nothing to run. Positive 8 is
                    * ResumeT3IntrDispatch (intc group). */
        if (num < 0) { dc_ps2k_fatal("entry trampoline return (-8)", num); return 0; }
        *ok = 0;
        return 0;

    /* ---------------- SBUS / IOP interrupt ---------------- */
    case 0x0A:     /* AddSbusIntcHandler(cause, handler): registration succeeds but the IOP never raises SBUS */
    case 0x0B:     /* RemoveSbusIntcHandler(cause) */
        once(&once_iop, "SBUS interrupt handler (IOP absent, never fires)", a0, a1);
        return 0;
    case 0x0C:     /* Interrupt2Iop(cpu_mode): raise interrupt on IOP */
        once(&once_iop, "Interrupt2Iop (no IOP)", a0, 0);
        return 0;

    /* ---------------- heap ---------------- */
    case 0x3D:     /* SetupHeap(start, size): heap is fixed by dc_psmem (RAM-backed PS2 range); returns its end */
    case 0x3E:     /* EndOfHeap: end of the RAM-backed heap above _end (original sbrk bounds against it) */
        return dc_psheap_end();

    /* ---------------- OSD config / GS params ---------------- */
    case 0x4A:     /* SetOsdConfigParam(ConfigParam*) */
        osd_cfg = *(uint32_t *)P(a0);
        return 0;
    case 0x4B:     /* GetOsdConfigParam(ConfigParam*) */
        *(uint32_t *)P(a0) = osd_cfg;
        return 0;
    case 0x6E:     /* SetOsdConfigParam2(Config2Param*, size, offset) */
    case 0x6F:     /* GetOsdConfigParam2(Config2Param*, size, offset): size bytes at byte offset */
        if (a2 >= 4 || a1 > 4 - a2) return (uint32_t)-1;
        if (n == 0x6E) memcpy(osd_cfg2 + a2, P(a0), a1);
        else           memcpy(P(a0), osd_cfg2 + a2, a1);
        return a1;
    case 0x4C:     /* GetGsHParam(p1, p2, p3): kernel stores 4 words, reports the first three */
        ((uint32_t *)P(a0))[0] = gs_h[0]; ((uint32_t *)P(a1))[0] = gs_h[1]; ((uint32_t *)P(a2))[0] = gs_h[2];
        return 0;
    case 0x4D:     /* GetGsVParam() */
        return (uint32_t)gs_v;
    case 0x4E:     /* SetGsHParam(a1..a4) */
        gs_h[0] = a0; gs_h[1] = a1; gs_h[2] = a2; gs_h[3] = a3;
        return 0;
    case 0x4F:     /* SetGsVParam(v) */
        gs_v = (int32_t)a0;
        return 0;
    case 0x80:     /* _GetGsDxDyOffset(mode, *dx, *dy, *dw, *dh): board GS offsets. Zero offsets, i.e. the
                    * same values the game itself uses when this syscall is unsupported (0x671FC8). */
        *(uint32_t *)P(a1) = 0; *(uint32_t *)P(a2) = 0; *(uint32_t *)P(a3) = 0; *(uint32_t *)P(t0) = 0;
        return 0;

    /* ---------------- TLB (recorded only, see tlb[]) ---------------- */
    case 0x54:     /* xlaunch: undocumented kernel launch hook */
        printf("ps2k: xlaunch unsupported, halting\n");
        arch_exit();
    case 0x55: {   /* PutTLBEntry(mask, hi, lo0, lo1): write at a free slot, returns index */
        once(&once_tlb, "TLB programming recorded only (DC MMU owned by dc_psmem)", a1, 0);
        int i = tlb_next++ % 48;
        tlb[i] = (tlb_ent){ a0, a1, a2, a3, 1 };
        return (uint32_t)i;
    }
    case 0x56:     /* _SetTLBEntry(index, mask, hi, lo0, lo1) */
        once(&once_tlb, "TLB programming recorded only (DC MMU owned by dc_psmem)", a2, 0);
        if (a0 >= 48) return (uint32_t)-1;
        tlb[a0] = (tlb_ent){ a1, a2, a3, t0, 1 };
        return 0;
    case 0x57: {   /* GetTLBEntry(index, *mask, *hi, *lo0, *lo1): 5th arg is stack on the EE (not forwarded) */
        if (a0 >= 48 || !tlb[a0].valid) return (uint32_t)-1;
        *(uint32_t *)P(a1) = tlb[a0].mask; *(uint32_t *)P(a2) = tlb[a0].hi; *(uint32_t *)P(a3) = tlb[a0].lo0;
        *(uint32_t *)P(t0) = tlb[a0].lo1;
        return 0;
    }
    case 0x58: {   /* ProbeTLBEntry(hi, *mask, *lo0, *lo1): 0 found, -1 not found */
        int i = tlb_probe(a0);
        if (i < 0) return (uint32_t)-1;
        *(uint32_t *)P(a1) = tlb[i].mask; *(uint32_t *)P(a2) = tlb[i].lo0; *(uint32_t *)P(a3) = tlb[i].lo1;
        return 0;
    }
    case 0x82:     /* _InitTLB: reset TLB to the kernel default */
        memset(tlb, 0, sizeof tlb); tlb_next = 0;
        return 0;
    case 0x59:     /* ExpandScratchPad(page): the full 16 KiB scratchpad is already mapped at 0x70000000 by
                    * dc_psmem, which is the post-condition of this call */
        return 0;

    /* ---------------- kernel patching (SCE libkernel init: Copy/GetEntryAddress/FindAddress/SetSyscall) ----
     * There is no EE kernel image to patch. SetSyscall is ignored (native handlers stay), GetEntryAddress /
     * FindAddress report "not found". Copy refuses kernel RAM destinations (0x80000000..0x80080000 would hit
     * SH-4 P1 boot ROM space). */
    case 0x5A: {   /* Copy(dest, src, size): returns dest */
        if (a0 >= 0x80000000u && a0 < 0x80080000u) { once(&once_syscall, "Copy into kernel RAM refused", a0, a2); return 0; }
        memcpy(P(a0), P(a1), a2);
        return a0;
    }
    case 0x5B:     /* GetEntryAddress(n): kernel handler address */
        once(&once_entry, "GetEntryAddress: no kernel image, returns 0", a0, 0);
        return 0;
    case 0x83:     /* FindAddress(start, end, pattern): search kernel RAM */
        once(&once_entry, "FindAddress: no kernel image, returns 0", a0, a1);
        return 0;
    case 0x74:     /* SetSyscall(n, handler) */
        once(&once_syscall, "SetSyscall ignored, native handler retained", a0, a1);
        return 0;

    /* ---------------- cache / CPU ---------------- */
    case 0x60:     /* KSeg0(mode): kseg0 cache coherency mode; DC cache config is fixed */
        return 0;
    case 0x61:     /* EnableCache(mask): DC caches stay enabled */
        return 0;
    case 0x62:     /* DisableCache(mask): cannot be disabled; write back so memory is consistent for DMA (purge: KOS
                    * dcache_wback_all() writes back nothing with the MMU on, src/dma/dc_dma.c dc_dma_wback) */
        dc_dcache_purge_all();
        return 0;
    case 0x63: case 0x67: {   /* GetCop0 / iGetCop0(reg) */
        switch (a0) {
        case 9:  return ps2_cop0_count();
        case 12: return ps2_cop0_status();
        case 15: return 0x00002E30;   /* PRId: Emotion Engine rev 3.0 */
        case 13: case 8: case 14: case 0: return 0;
        default: once(&once_cop, "GetCop0: register not modelled, 0", a0, 0); return 0;
        }
    }
    case 0x64: case 0x68: {   /* FlushCache(mode) / iFlushCache */
        /* 0 writeback dcache; 1 invalidate dcache; 2 invalidate icache; 3 both. Nothing to do: the EE's DMAC, SIF and IPU
         * are CPU code here and read through the same cache (the 0x2/0x3 "uncached" views are cached and share its index);
         * real DMA writes back or purges its own range (dc_dma_wback in submit, dc_dma_purge in dc_disc.c). A purge emptied
         * the whole 16 KiB twice an update. Icache: game code is AOT-translated and never changes at run time. */
        return 0;
    }
    case 0x66: case 0x6A:  /* CpuConfig / iCpuConfig(op): dual-issue / icache / dcache enable: DC fixed. Returns
                            * the config bits that are "on" (dual issue + both caches). */
        return 0x7;

    /* ---------------- SIF (EE<->IOP link). No IOP on DC: IOP services (sound, pad, disc, memory card) are
     * replaced at their EE-side library entry points. ---------------- */
    case 0x6B:     /* sceSifStopDma: disable SIF0 */
        return 0;
    case 0x76:     /* sceSifDmaStat(trid) / isceSifDmaStat: -1 = transfer not queued/finished (nothing is ever
                    * pending since SetDma delivers nothing) */
        return (uint32_t)-1;
    case 0x77:     /* sceSifSetDma(dmat, count) / isceSifSetDma: returns transfer id (0 = failure) */
        return dc_ps2k_sif_setdma((const uint32_t *)P(a0), a1);
    case 0x78:     /* sceSifSetDChain / isceSifSetDChain */
        return 0;
    case 0x79: case 0x7A: {   /* sceSifSetReg(reg, val) / sceSifGetReg(reg) */
        static uint32_t sifreg[32] = { [4] = 0x60000 };   /* SIF_REG_SMFLAG: SIF_STAT_SIFINIT|CMDINIT */
        uint32_t r = a0 & 0x80000000u ? 16 + (a0 & 15) : (a0 & 15);
        if (n == 0x79) { uint32_t old = sifreg[r]; sifreg[r] = a1; return old; }
        return sifreg[r];
    }

    /* ---------------- misc ---------------- */
    case 0x72:     /* SetPgifHandler(handler): PS1-mode graphics interface interrupt; never raised on DC */
        return 0;
    case 0x75: {   /* _print(fmt, ...): kernel debug printf (disabled on retail kernels; here goes to serial) */
        uint32_t va[4] = { a1, a2, a3, t0 };
        kprint(a0, va);
        return 0;
    }
    case 0x7C:     /* Deci2Call(func, param): DECI2 host debug link; only KPuts (0x10) is meaningful */
        if (a0 == 0x10) {
            const char *s = P(*(uint32_t *)P(a1));
            fputs(s, stdout);
            return 0;
        }
        once(&once_deci, "Deci2Call: no DECI2 host, returns -1", a0, 0);
        return (uint32_t)-1;
    case 0x7E:     /* MachineType: retail console flags = 0 */
        return 0;
    case 0x7F:     /* GetMemorySize: PS2 EE RAM */
        return 32u << 20;
    default:
        *ok = 0;
        return 0;
    }
}
int dc_ps2k_sys(int n, int32_t num, const uint32_t *a, uint32_t *ret) {
    int ok = 1;
    *ret = sys_call(n, num, a[0], a[1], a[2], a[3], a[4], a[5], &ok);
    return ok;
}
