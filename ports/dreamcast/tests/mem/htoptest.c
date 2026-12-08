/* htop guard test (src/platform/dc_stackguard.c, src/mem/htop_guard.patch). The htop guard covers the RAM between
 * the KOS heap and the main stack. KOS malloc grows into that RAM (mm_sbrk limit = main stack bottom), so a malloc
 * block carved there is the KOS heap, not a foreign write; a store above the current brk still is one.
 * Built twice: htoptest.elf includes the PATCHED stackguard (SG_SRC), htoptest_old.elf the tree's copy (shows
 * the false FOREIGN WRITE of the b10 RAM32 boot: 192 KiB block at the PS2 heap end).
 * Serial: "TEST <name> PASS|FAIL", "HTOPTEST DONE <fails>". */
#include SG_SRC
#include <string.h>

uintptr_t dc_psheap_phys_end;                          /* dc_psmem.c: end of the PS2 heap backing */
uint32_t dc_psheap_end(void) { return 0x01F30000u; }   /* PS2 EndOfHeap */
void dc_trace_dump(void) {}

static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)

static uintptr_t brk_now(void) { return (uintptr_t)sbrk(0) | 0x80000000u; }

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    /* the psmem block: one large memalign, the newest KOS heap block at guard time (as in the game boot) */
    uint8_t *ps = memalign(1u << 20, 4u << 20);
    if (!ps) { printf("HTOPTEST no memory\nHTOPTEST DONE 1\n"); return 0; }
    dc_psheap_phys_end = (uintptr_t)ps + (4u << 20);
    dc_stack_guard_main();
    int h = -1;
    for (int i = 0; i < nstk; i++) if (!strcmp(stk[i].name, "htop")) h = i;
    CHECK("htop_registered", h >= 0, "no htop region");
    if (h < 0) { printf("HTOPTEST DONE %d\n", fails); return 0; }
    uintptr_t lo0 = stk[h].lo, hi = stk[h].hi;
    printf("INFO htop [%08lx,%08lx) brk %08lx psheap end %08lx\n", (unsigned long)lo0, (unsigned long)hi,
           (unsigned long)brk_now(), (unsigned long)dc_psheap_phys_end);
    CHECK("htop_above_psheap", lo0 >= dc_psheap_phys_end + 16, "lo %08lx", (unsigned long)lo0);
    dc_stack_check("t0");
    CHECK("clean_at_start", !breached, "breach before any write");

    /* b10 case: a 192 KiB block after the PS2 heap (KOS heap growth into the guarded RAM), filled with data.
     * The memalign slack below the psmem block is taken first, so the block comes from the top as in the game. */
    for (int k = 0; k < 64; k++) { void *s = malloc(0x4000); if (!s || (uintptr_t)s > (uintptr_t)ps) { free(s); break; } }
    uint8_t *q = malloc(0x30000);
    CHECK("block_in_htop", q && (uintptr_t)q + 0x30000 > lo0, "q %p not in the guarded range", (void *)q);
    if (q) memset(q, 0x08, 0x30000);
    printf("INFO block %p..%p brk %08lx chunk size word %08lx\n", (void *)q, (void *)(q + 0x30000),
           (unsigned long)brk_now(), q ? (unsigned long)*(volatile uint32_t *)((uintptr_t)q - 4) : 0ul);
    dc_stack_check("t1");
    CHECK("heap_growth_not_foreign", !breached, "malloc block reported as a foreign write");
    dc_stack_report();

    /* a store above the current brk (no malloc block there) must still be caught */
    breached = 0;
    uintptr_t w = (brk_now() + 0x40 + 15) & ~(uintptr_t)15;
    if (w + 4 < hi) *(volatile uint32_t *)w = 0x12345678u;
    dc_stack_check("t2");
    CHECK("wild_write_caught", breached, "store at %08lx above brk not reported", (unsigned long)w);
    printf("HTOPTEST DONE %d\nUNLEASHED-DC: exit\n", fails);
    return 0;
}
