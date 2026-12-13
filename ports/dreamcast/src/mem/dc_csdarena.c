/* CSD UI data arena: the CSD library's game-heap blocks that would go to TEMP live in a never-paged block instead
 * (docs/MEMORY_FIT.md section 21, i22).
 *
 * Why: the HUD reads its CSD project / scene / cast / animation data every frame (CsdmProject_GetSceneByKey callers,
 * the scene / cast / keyframe walks at 0x287070-0x28C200, their strcmp). In TEMP those blocks are spread over 30+
 * ANON pages they share with other owners, so every frame touches pages the clock has just compressed. g55 DR peak
 * (w13-w19, 15 s, tests/mem/heapws.py): CSD blocks own 24% of all restores (411 of 1705; 346 in TEMP), and 47% of
 * the faults on the per-window top-8 hot pages are CSD code. The TEMP CSD set is 930 KiB at DR, 530 KiB at night.
 *
 * What: func_00222D40 is the Alloc method (vtable slot 3) of the allocator object the CSD library allocates through
 * (D_00873170: csd SetAllocator func_0028DEC0 / GetAllocator func_0028DEE0; func_0028DEF0 = slot 7 -> slot 3, the
 * aligned slot 5 -> slot 3). Its wrap sends the calls on that object that the original Heap_Alloc would put in TEMP
 * itself (heap stack top 11; not the TEMP_SMALL path: flag bit 0 and size < 0x401) to the game's own block allocator
 * (func_000D5BE0) on a 13th heap descriptor whose memory is CA_SIZE bytes at CA_VA, in the PS2 VA hole above
 * EndOfHeap (0x01F30000 .. 0x02000000, the original crt0 main stack, unused on DC), mapped DIRECT (64 KiB pages, the three EE
 * views like the old DIRECT window) onto one block carved from the ANON pool at the first such call. Never paged:
 * no restores, no stores, no zram for those bytes; the pool is CA_SIZE smaller, the TEMP pages the data used to
 * share are left to their other owners (or never touched).
 * Same semantics as TEMP: block headers, alignment (64 bytes), best fit, frees are the game's (func_000D54F0 ->
 * func_000D57A0 by the header's owner word = this descriptor; src/mem/dc_heaprel.c passes non-ANON addresses to it,
 * src/mem/dc_heapshadow.c leaves foreign descriptors to the originals), and the lifetime: when TEMP is laid out again
 * (func_000D5F50 / D5E20 on TEMP's descriptor: layout switches, heap resets) the arena is too (its blocks die with
 * TEMP's; csdmemo forgets them). Arena full: the call goes to the original (TEMP), as before. No carve or no mapping:
 * everything stays original. Game thread only (the heap functions are). */
#include <stdint.h>
#ifdef CA_HOST                    /* tests/mem/csdarena_host.c: carve, mapping, report */
void *ca_carve(uint32_t bytes);
int ca_map(uint32_t va, uint32_t phys, uint32_t size);
#define CA_LOCK()    0
#define CA_UNLOCK(o) ((void)(o))
#else
#include <stdio.h>
#include <arch/irq.h>
#include "dc_vmem.h"
#define ca_carve(b)  dc_vm_anon_carve(b)
#define CA_LOCK()    irq_disable()
#define CA_UNLOCK(o) irq_restore(o)
static int ca_map(uint32_t va, uint32_t phys, uint32_t size) {   /* EE views 0, uncached, uncached accelerated */
    static const uint32_t views[3] = { 0, 0x20000000u, 0x30000000u };
    int bad = 0;
    for (int v = 0; v < 3 && !bad; v++) bad = dc_vm_add_direct(views[v] | va, phys, size, DC_VM_64K, DC_VM_RW, 1) != 0 ? v + 1 : 0;
    return bad;               /* 0 = all mapped; k = view k-1 failed (views before it are mapped) */
}
#endif
#define CA_VA    0x01F30000u      /* PS2_HEAP_END (src/platform/dc_psmem.c): ANON ends here */
#define CA_SIZE  0x00090000u      /* 9 frames (i23): all of night's TEMP CSD set (530 KiB), DR's first-loaded project
                                   * blocks (233 + 202 + 75 KiB, the most-read ones); the rest falls back to TEMP */
#define DESC     0x00877280u      /* 12 x 0x30 heap descriptors */
#define TEMP_D   (DESC + 11u * 0x30u)
#define HSTK     0x00872C90u      /* u8 heap stack; top index at HTOP (Heap_Alloc, src/gameplay/Heap_Alloc_000D6550.cpp) */
#define HTOP     0x00872C98u
#define HFLAG    0x00872C9Cu      /* bit 0: TEMP allocations < 0x401 go to TEMP_SMALL */
#define CSD_ALLOC 0x00873170u     /* CSD library allocator object (gp - 0x4E00) */
#define RD(a)    (*(volatile uint32_t *)(uintptr_t)(a))
#define RD8(a)   (*(volatile uint8_t *)(uintptr_t)(a))

static uint32_t ca_desc[12] __attribute__((aligned(32)));    /* the 13th descriptor (0x30 bytes, same layout) */
static int ca_on;                                             /* 0 untried, 1 on, -1 off */
static struct { uint32_t allocs, bytes, fall, fallb, fallmax, resets, dropped, hw, used_hw; } cs;

extern uint32_t __real_func_00222D40(uint32_t self, uint32_t n);
extern uint32_t __real_func_000D5BE0(uint32_t d, uint32_t n);
extern void __real_func_000D5F50(uint32_t t, uint32_t base, uint32_t size);
extern void dc_csdmemo_freed(uint32_t lo, uint32_t hi) __attribute__((weak));

static void ca_init(void) {
    ca_on = -1;
    void *blk = ca_carve(CA_SIZE);
    if (!blk) {
#ifndef CA_HOST
        printf("csdarena: off (no %lu KiB carve)\n", (unsigned long)(CA_SIZE >> 10));
#endif
        return;
    }
    int o = CA_LOCK(), bad = ca_map(CA_VA, (uint32_t)(uintptr_t)blk & 0x1FFFFFFFu, CA_SIZE);
    CA_UNLOCK(o);
    if (bad) {   /* views mapped before the failure stay mapped onto the block: keep it (nothing uses the arena) */
#ifndef CA_HOST
        if (bad == 1) dc_vm_anon_uncarve(blk);
        printf("csdarena: off (view %d of %08lx not mapped)\n", bad - 1, (unsigned long)CA_VA);
#endif
        return;
    }
    __real_func_000D5F50((uint32_t)(uintptr_t)ca_desc, CA_VA, CA_SIZE);   /* one free block, 0x40-byte headers */
    ca_on = 1;
}
static uint32_t ca_used(void) {   /* arena bytes in blocks not on its free list (walk bounded) */
    uint32_t f = 0, b = ca_desc[5], k = 0;
    for (; b && k < 4096; k++, b = RD(b + 0xC)) f += RD(b + 0x10) >> 1;
    return ca_desc[2] - f;
}

uint32_t __wrap_func_00222D40(uint32_t self, uint32_t n) {
    if (ca_on >= 0 && self == RD(CSD_ALLOC) && RD8(HSTK + RD8(HTOP)) == 11u && !((RD(HFLAG) & 1u) && n < 0x401u)) {
        if (!ca_on) ca_init();
        if (ca_on > 0) {
            uint32_t p = __real_func_000D5BE0((uint32_t)(uintptr_t)ca_desc, n);
            if (p) {
                uint32_t sz = RD(p - 0x40u + 0x10u) >> 1, end = p - 0x40u + sz - CA_VA, u;
                cs.allocs++; cs.bytes += sz;
                if (end > cs.hw) cs.hw = end;
                if ((u = ca_used()) > cs.used_hw) cs.used_hw = u;
                return p;
            }
            cs.fall++; cs.fallb += n;
            if (n > cs.fallmax) cs.fallmax = n;
        }
    }
    return __real_func_00222D40(self, n);
}

/* src/mem/dc_heapshadow.c, after a heap (re)layout: TEMP's blocks are gone, so are the arena's */
void dc_csdarena_relaid(uint32_t t) {
    if (ca_on <= 0 || t != TEMP_D) return;
    cs.dropped += ca_desc[3];
    cs.resets++;
    if (dc_csdmemo_freed) dc_csdmemo_freed(CA_VA, CA_VA + CA_SIZE);
    __real_func_000D5F50((uint32_t)(uintptr_t)ca_desc, CA_VA, CA_SIZE);
}

#ifdef CA_HOST
uint32_t ca_desc_addr(void) { return (uint32_t)(uintptr_t)ca_desc; }
int ca_state(void) { return ca_on; }
void ca_stats(uint32_t *v) {
    v[0] = cs.allocs; v[1] = cs.bytes; v[2] = cs.fall; v[3] = cs.fallb; v[4] = cs.resets; v[5] = cs.dropped;
    v[6] = cs.hw; v[7] = cs.used_hw; v[8] = ca_on > 0 ? ca_used() : 0;
}
#else
void dc_csdarena_report(void) {   /* after the "heaprel:" line (src/mem/dc_heaprel.c) */
    if (ca_on <= 0) { printf("csdarena: %s\n", ca_on ? "off" : "unused (no CSD allocation in TEMP yet)"); return; }
    printf("csdarena: %lu KiB at %08lx never paged: %lu blocks now (%lu KiB, high-water %lu KiB, extent %lu KiB); "
           "%lu allocs (%lu KiB) served, %lu went to TEMP (%lu KiB, largest %lu B); %lu TEMP layouts (%lu blocks dropped)\n",
           (unsigned long)(CA_SIZE >> 10), (unsigned long)CA_VA, (unsigned long)ca_desc[3], (unsigned long)(ca_used() >> 10),
           (unsigned long)(cs.used_hw >> 10), (unsigned long)(cs.hw >> 10), (unsigned long)cs.allocs,
           (unsigned long)(cs.bytes >> 10), (unsigned long)cs.fall, (unsigned long)(cs.fallb >> 10),
           (unsigned long)cs.fallmax, (unsigned long)cs.resets, (unsigned long)cs.dropped);
}
#endif
