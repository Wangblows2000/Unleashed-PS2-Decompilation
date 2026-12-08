#include "dc_psmem.h"
#include "dc_disc.h"
#include <arch/mmu.h>
#include "../mem/dc_vmem.h"
#include "../mem/dc_cold.h"
#include <arch/arch.h>
#include <malloc.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

void *dc_psheap_mem;
uint32_t dc_psheap_mb;       /* whole 1 MiB pages */
uint32_t dc_psheap_tail;     /* extra 64 KiB pages after them */
uintptr_t dc_psheap_phys_end; /* SH-4 address just past the last heap page backing (diagnostics) */
/* Window page [0x600000,0x700000) holds the original MIPS .text (ends 0x6FF1E0, never executed or read on DC: code is
 * AOT-translated) plus 3.5 KiB of data at [0x6FF200,0x700000). Only that 4 KiB is mapped (own backing); the 1 MiB
 * of RAM behind the page becomes heap page 0 at PS2 0xA00000. A stray access to the text range is a TLB miss
 * (identifiable fault), never silent corruption. */
#define TEXT_PAGE_DATA 0x006FF000u
static uint8_t text_page_data[0x1000] __attribute__((aligned(0x1000)));
uint32_t dc_psheap_end(void) { return DC_PSMEM_HI + dc_psheap_mb * (1u << 20) + dc_psheap_tail * (1u << 16); }

/* KOS heap left for platform code after the PS2 heap is carved out. Measured (WD line, 2026-12-07): ~300 KiB of
 * non-window KOS heap in use at the first game frames; 1 MiB keeps headroom for thread stacks / file buffers. */
#define PSHEAP_RESERVE (1024u << 10)
#define PS2_HEAP_END 0x01F30000u   /* original EndOfHeap: 32 MiB EE RAM minus the 0xD0000 main stack (crt0) */
#define UTLB_STATIC_MAX 62  /* SH-4 UTLB has 64 entries; KOS mmu_page_map_static does not bound-check */

int dc_psmem_init(const char *disc_path) {
    const uint32_t size = DC_PSMEM_HI - DC_PSMEM_LO, mb = 1u << 20;
    dc_disc_file f;
    uint8_t *mem;
    uint32_t i;
    if (dc_disc_open(disc_path, &f) != 0 || f.size > size) {
        printf("psmem: %s missing or too large\n", disc_path);
        return -1;
    }
    /* One 1 MiB-aligned block: data window, then the original malloc heap (n x 1 MiB + t x 64 KiB pages).
     * A single allocation pays the 1 MiB alignment slack once. The game's own sbrk (0x658960) grows the pointer
     * at 0x77BF64 from _end (0x9A6980) up to EndOfHeap(); heap pointers stay original PS2 addresses. */
    {
#ifndef DC_WATCH_ADDR
        {   /* COLD=1: the dc_cold frame pool is taken first, the PS2 heap gets what is left (src/mem/dc_cold.c) */
            extern int dc_cold_prealloc(unsigned nframes) __attribute__((weak));
            if (dc_cold_prealloc && dc_cold_prealloc(DC_COLD_FRAMES) != 0) printf("psmem: no memory for the dc_cold frame pool\n");
        }
#endif
        struct mallinfo mi = mallinfo();
        uintptr_t brk = (uintptr_t)sbrk(0);
        uint32_t freeb = (uint32_t)(_arch_mem_top - (brk | 0x80000000u)) + (uint32_t)mi.fordblks;   /* 16 or 32 MiB (KOS detects) */
        uint32_t avail = freeb > PSHEAP_RESERVE + size ? freeb - PSHEAP_RESERVE - size : 0;
#ifndef DC_WATCH_ADDR
        /* dc_vmem DIRECT regions wire no UTLB entries: the heap is bounded by RAM and by the ORIGINAL EndOfHeap.
         * crt0 (0x000D0198) calls SetupThread(gp, stack -1, size 0xD0000) and SetupHeap(_end, -1): the EE kernel puts
         * the main stack at the top of the 32 MiB RAM and ends the heap below it, at 0x02000000 - 0xD0000. */
#define PSHEAP_TMAX(n) 15u
        if (avail > PS2_HEAP_END - DC_PSMEM_HI - mb) avail = PS2_HEAP_END - DC_PSMEM_HI - mb;   /* - mb: reclaimed page */
        uint32_t n = avail / mb, t, tmax;
#else
        /* per view: 3 window 1 MiB pages + 1 4 KiB page (= size / mb) + n + 1 heap pages (+1 = reclaimed text page) */
#define PSHEAP_TMAX(n) ((UTLB_STATIC_MAX - 4 - 3 * (size / mb + (n) + 1)) / 3)
        uint32_t n = avail / mb, t, tmax;
        /* UTLB bound: 3 views x (window pages + n + 1 heap pages) + 4 scratchpad pages <= UTLB_STATIC_MAX */
        if (n > (UTLB_STATIC_MAX - 4) / 3 - size / mb - 1) n = (UTLB_STATIC_MAX - 4) / 3 - size / mb - 1;
#endif
        tmax = PSHEAP_TMAX(n);
        t = (avail - n * mb) >> 16;
        if (t > tmax) t = tmax;
        for (;;) {
            if ((mem = memalign(mb, size + n * mb + (t << 16)))) break;
            if (t) t--; else if (n) { n--; t = PSHEAP_TMAX(n); if (t > 15) t = 15; } else break;
        }
        if (!mem) { printf("psmem: no memory for %u bytes\n", (unsigned)size); return -1; }
        dc_psheap_mem = mem + size; dc_psheap_mb = n + 1; dc_psheap_tail = t;
        dc_psheap_phys_end = (uintptr_t)mem + size + n * mb + (t << 16);
        printf("psmem: heap %u MiB (1 reclaimed from the text page) + %u x 64 KiB at PS2 %#x (free before %u KiB, reserve %u KiB)\n", (unsigned)(n + 1), (unsigned)t,
               (unsigned)DC_PSMEM_HI, (unsigned)(freeb >> 10), (unsigned)(PSHEAP_RESERVE >> 10));
    }
    {   /* DCZ1 (tools/make_psdata.py) is inflated while it is read; a stored image reads as before */
        long got = dc_disc_read_file_z(&f, mem, size);
        if (got < 0) { printf("psmem: read failed\n"); return -1; }
        memset(mem + got, 0, size - (uint32_t)got);
    }
    memcpy(text_page_data, mem + (TEXT_PAGE_DATA - DC_PSMEM_LO), sizeof text_page_data);
    memset(mem, 0, mb);   /* now heap page 0 */
    mmu_init_basic();
#ifndef DC_WATCH_ADDR   /* dynamic UTLB (dc_vmem) */
    /* Window + heap at the original addresses, plus the EE uncached (0x20000000|a) and uncached-accelerated
     * (0x30000000|a) views of the same pages: game code ORs those into pointers for DMA-coherent writes.
     * SH-4 operand cache index bits lie inside the 1 MiB page offset, so the aliases stay coherent.
     * dc_vmem DIRECT regions (src/mem/dc_vmem.c): the UTLB is refilled on demand instead of wiring ~58 static
     * entries, so the heap size is no longer bounded by the UTLB and dc_cold has replaceable entries. */
    {
        static const uint32_t views[3] = { 0, 0x20000000u, 0x30000000u };
        uint32_t v;
        if (dc_vm_init(NULL, 0) != 0) goto fail;   /* DIRECT regions only; dc_cold_init adds the frame pool */
        for (v = 0; v < 3; v++) {
            if (dc_vm_add_direct(views[v] | (DC_PSMEM_LO + mb), ((uintptr_t)mem + mb) & 0x1FFFFFFFu, size - mb, DC_VM_1M, DC_VM_RW, 1) != 0)
                goto fail;   /* window pages 1..3 (page 0 = text, reclaimed) */
            if (dc_vm_add_direct(views[v] | TEXT_PAGE_DATA, (uintptr_t)text_page_data & 0x1FFFFFFFu, 0x1000, DC_VM_4K, DC_VM_RW, 1) != 0)
                goto fail;
            if (dc_vm_add_direct(views[v] | DC_PSMEM_HI, (uintptr_t)mem & 0x1FFFFFFFu, mb, DC_VM_1M, DC_VM_RW, 1) != 0)
                goto fail;   /* heap page 0 = reclaimed text-page RAM */
            if (dc_psheap_mb > 1 && dc_vm_add_direct(views[v] | (DC_PSMEM_HI + mb), (uintptr_t)dc_psheap_mem & 0x1FFFFFFFu,
                                                     (dc_psheap_mb - 1) * mb, DC_VM_1M, DC_VM_RW, 1) != 0)
                goto fail;
            if (dc_psheap_tail && dc_vm_add_direct(views[v] | (DC_PSMEM_HI + dc_psheap_mb * mb),
                                                   ((uintptr_t)dc_psheap_mem + (dc_psheap_mb - 1) * mb) & 0x1FFFFFFFu,
                                                   dc_psheap_tail << 16, DC_VM_64K, DC_VM_RW, 1) != 0)
                goto fail;
        }
        if (0) { fail: printf("psmem: TLB region setup failed\n"); return -1; }
    }
    {   /* EE scratchpad RAM (16 KiB at 0x70000000, CPU- and DMA-addressable): game packet code may build in it */
        static uint8_t spr[0x4000] __attribute__((aligned(0x4000)));
        if (dc_vm_add_direct(0x70000000u, (uintptr_t)spr & 0x1FFFFFFFu, 0x4000, DC_VM_4K, DC_VM_RW, 1) != 0) {
            printf("psmem: scratchpad map failed\n"); return -1;
        }
    }
#else   /* dev write watch needs the per-page static map below */
    /* Window + heap at the original addresses, plus the EE uncached (0x20000000|a) and uncached-accelerated
     * (0x30000000|a) views of the same pages: game code ORs those into pointers for DMA-coherent writes.
     * SH-4 operand cache index bits lie inside the 1 MiB page offset, so the aliases stay coherent. */
    {
        static const uint32_t views[3] = { 0, 0x20000000u, 0x30000000u };
        uint32_t v;
        for (v = 0; v < 3; v++) {
            for (i = 1; i < size / mb; i++)   /* window pages 1..3 (page 0 = text, reclaimed) */
                if (mmu_page_map_static(views[v] | (DC_PSMEM_LO + i * mb), ((uintptr_t)mem + i * mb) & 0x1FFFFFFFu, PAGE_SIZE_1M, MMU_ALL_RDWR, true) != 0)
                    goto fail;
            if (mmu_page_map_static(views[v] | TEXT_PAGE_DATA, (uintptr_t)text_page_data & 0x1FFFFFFFu, PAGE_SIZE_4K, MMU_ALL_RDWR, true) != 0)
                goto fail;
            for (i = 0; i < dc_psheap_mb; i++) {   /* heap page 0 = reclaimed text-page RAM, then the allocated pages */
                uintptr_t base = i == 0 ? (uintptr_t)mem : (uintptr_t)dc_psheap_mem + (i - 1) * mb;
                page_prot_t prot = MMU_ALL_RDWR;
#ifdef DC_WATCH_ADDR   /* dev write watch (dc_mips_rt.c wp_ls): view-0 page of the watched word read-only */
                { extern uint32_t dc_wp_lo, dc_wp_hi, dc_wp_phys;
                  if (v == 0 && (uint32_t)DC_WATCH_ADDR - (DC_PSMEM_HI + i * mb) < mb) {
                      prot = MMU_KERNEL_RDONLY; dc_wp_lo = DC_PSMEM_HI + i * mb; dc_wp_hi = dc_wp_lo + mb; dc_wp_phys = base & 0x1FFFFFFFu;
                      printf("psmem: write watch page %#lx read-only\n", (unsigned long)dc_wp_lo); } }
#endif
                if (mmu_page_map_static(views[v] | (DC_PSMEM_HI + i * mb), base & 0x1FFFFFFFu, PAGE_SIZE_1M, prot, true) != 0)
                    goto fail;
            }
            for (i = 0; i < dc_psheap_tail; i++) {
                uintptr_t base = (uintptr_t)dc_psheap_mem + (dc_psheap_mb - 1) * mb + (i << 16);
                if (mmu_page_map_static(views[v] | (DC_PSMEM_HI + dc_psheap_mb * mb + (i << 16)), base & 0x1FFFFFFFu, PAGE_SIZE_64K, MMU_ALL_RDWR, true) != 0)
                    goto fail;
            }
        }
        if (0) { fail: printf("psmem: static TLB map failed\n"); return -1; }
    }
    {   /* EE scratchpad RAM (16 KiB at 0x70000000, CPU- and DMA-addressable): game packet code may build in it */
        static uint8_t spr[0x4000] __attribute__((aligned(0x4000)));
        for (i = 0; i < 4; i++)
            if (mmu_page_map_static(0x70000000u + i * 0x1000u, ((uintptr_t)spr & 0x1FFFFFFFu) + i * 0x1000u, PAGE_SIZE_4K, MMU_ALL_RDWR, true) != 0) {
                printf("psmem: scratchpad map failed\n"); return -1;
            }
    }
#endif
    {   /* PS2 code pointers in the data (vtables etc.) -> SH-4 functions; table generated by tools/gamelink.py */
        extern const struct { uint32_t at; void (*fn)(void); } game_fnptr[];
        for (i = 0; game_fnptr[i].at; i++) if (game_fnptr[i].at >= TEXT_PAGE_DATA) *(volatile uint32_t *)game_fnptr[i].at = (uint32_t)game_fnptr[i].fn;
        printf("psmem: %u code pointers patched\n", (unsigned)i);
    }
    printf("psmem: mapped %u KiB at %#x (phys %p)\n", (unsigned)(size >> 10), (unsigned)DC_PSMEM_LO, mem);
    return 0;
}
