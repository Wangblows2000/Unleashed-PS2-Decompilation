/* The exception hook that answers PS2 hardware register accesses (src/platform/dc_mips_rt.c) while the UTLB does not hold the page of the
 * accessing code. On the SH-4 that code goes on running from the ITLB after its UTLB entry was replaced; Flycast's fast MMU keeps replaced
 * entries, so here a handler in front of the hook empties the UTLB: what the console has now and then, at every access.
 * A hook that loads from a paged address stops with "FAULT: double". Each case runs in a paged (thread filled) and in a 4 KiB part page.
 * Serial: "TEST <name> PASS|FAIL", "HWTRAPTEST DONE <fails>". */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdint.h>
#include <arch/mmu.h>
#include "mem/dc_vmem.h"

extern void dc_fault_hook_install(void);
extern volatile uint32_t dc_hwtrap_count;
void dc_ps2k_stack_report(void) { }
static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define PG DC_VM_FRAME
#define NP 6
#define VA_CODE 0x40000000u
#define VA_DATA 0x50000000u

/* the device layer: registers that also read PS2 memory (a channel start does), and block now and then */
static uint32_t reg[64], sum; static unsigned nw, in_exc;
uint32_t dc_hw_r32(uint32_t a) { in_exc += irq_inside_int(); return reg[a >> 2 & 63]; }
uint32_t dc_hw_r16(uint32_t a) { return dc_hw_r32(a & ~3u) >> ((a & 2) * 8) & 0xFFFF; }
uint32_t dc_hw_r8(uint32_t a) { return dc_hw_r32(a & ~3u) >> ((a & 3) * 8) & 0xFF; }
void dc_hw_w32(uint32_t a, uint64_t v) {
    in_exc += irq_inside_int(); reg[a >> 2 & 63] = (uint32_t)v;
    if (!irq_inside_int()) { sum += *(volatile uint32_t *)(uintptr_t)(VA_DATA + (nw * 0x11000u) % 0x80000u); if (!(nw & 63)) thd_sleep(1); }
    nw++;
}
void dc_hw_w16(uint32_t a, uint64_t v) { dc_hw_w32(a & ~3u, v); }
void dc_hw_w8(uint32_t a, uint64_t v) { dc_hw_w32(a & ~3u, v); }

/* copied into the paged image: func_004FFC00's store pair (console crash 28 Dec 2026), a load, both in delay slots */
extern char t_pair[], t_slot[], t_load[], t_end[];
__asm__(
"    .section .text.hwtrap_code,\"ax\"\n    .align 5\n"
"    .global _t_pair\n_t_pair:\n    mov.l r5,@r4\n    mov.l r6,@(4,r4)\n    rts\n    mov r4,r0\n    nop\n    nop\n    nop\n    nop\n"
"    .align 5\n    .global _t_slot\n_t_slot:\n    mov #7,r0\n    rts\n    mov.l r5,@r4\n    mov #0,r0\n    nop\n    nop\n    nop\n    nop\n"
"    .align 5\n    .global _t_load\n_t_load:\n    mov r4,r1\n    mov.l @r1+,r0\n    mov.l @r1,r2\n    rts\n    add r2,r0\n    nop\n    nop\n    nop\n"
"    .align 5\n    .global _t_end\n_t_end:\n    .text\n");
typedef uint32_t (*f3)(uint32_t, uint32_t, uint32_t);

static uint8_t *img;
extern volatile uint32_t dc_vm_fault_va;
static int parts;
static int part_copy(void *frame, uint32_t va, int last) {
    (void)last;
    if (frame) memcpy((uint8_t *)frame + va % PG, img + (va - VA_CODE), DC_VM_PART);
    return 0;
}
static int fill(void *dst, uint32_t va, uint32_t len, void *arg) {
    (void)arg;
    if (parts) { const uint32_t o = dc_vm_fault_va % PG & ~(DC_VM_PART - 1); memcpy((uint8_t *)dst + o, img + (va - VA_CODE) + o, DC_VM_PART); return DC_VM_FILL_PART; }
    memcpy(dst, img + (va - VA_CODE), len); return 0;
}
static irq_cb_t hook[2]; static unsigned ndrop;
static void drop(irq_t code, irq_context_t *ctx, void *data) {
    const uint32_t tea = *(volatile uint32_t *)0xFF00000Cu;
    irq_cb_t *h = data;
    if (tea >= 0x10000000u && tea < 0x12010000u) { dc_vm_flush(); ndrop++; }
    h->hdl(code, ctx, h->data);
}
static volatile int stop; static volatile uint32_t ticks;
static void *other(void *p) { (void)p; while (!stop) { ticks++; thd_pass(); } return 0; }

static void run(const char *name, uint32_t off) {
    unsigned bad = 0, n0 = ndrop; const uint32_t c0 = dc_hwtrap_count;
    for (uint32_t i = 0; i < 600; i++) {
        const uint32_t b = VA_CODE + (i % NP) * PG + off, x = i * 2654435761u;
        if (((f3)(uintptr_t)b)(0x12000080u, x, ~x) != 0x12000080u || reg[32] != x || reg[33] != ~x) bad++;
        if (((f3)(uintptr_t)(b + 32))(0x120000D0u, x, 0) != 7 || reg[52] != x) bad++;
        if (((f3)(uintptr_t)(b + 64))(0x12000080u, 0, 0) != 0xFFFFFFFFu) bad++;
    }
    char t[48]; snprintf(t, sizeof t, "%s_values", name);
    CHECK(t, !bad, "%u wrong", bad);
    snprintf(t, sizeof t, "%s_traps", name);
    CHECK(t, ndrop - n0 >= 3000 && dc_hwtrap_count - c0 == 3000, "dropped %u, answered %lu", ndrop - n0, (unsigned long)(dc_hwtrap_count - c0));
}
int main(void) {
    printf("HWTRAPTEST START\n");
    mmu_init_basic();
    dc_vm_init(memalign(PG, 4 * PG), 4);                  /* 6 pages in 4 frames: evictions too */
    img = memalign(32, NP * PG); memset(img, 0, NP * PG);
    for (int p = 0; p < NP; p++) for (int k = 0; k < 2; k++) memcpy(img + p * PG + k * 0x5000, t_pair, t_end - t_pair);
    uint8_t *d = memalign(PG, 8 * PG); memset(d, 0, 8 * PG);
    dc_vm_add_direct(VA_DATA, (uintptr_t)d & 0x1FFFFFFFu, 8 * PG, DC_VM_64K, DC_VM_RW, 1);
    dc_vm_add_paged(VA_CODE, NP * PG, NULL, fill, NULL);
    dc_fault_hook_install();
    static const irq_t c[2] = { EXC_DTLB_MISS_READ, EXC_DTLB_MISS_WRITE };
    for (int k = 0; k < 2; k++) { hook[k] = irq_get_handler(c[k]); irq_set_handler(c[k], drop, &hook[k]); }
    kthread_t *t = thd_create(0, other, 0);
    run("page", 0);
    dc_vm_set_part(VA_CODE, part_copy); parts = 1;
    run("part", 0x5000);
    const int o = irq_disable();                          /* ps2_di: a masked thread's access must work too, without blocking */
    nw = 1; const uint32_t r = ((f3)(uintptr_t)(VA_CODE + ((600 - 1) % NP) * PG + 0x5000))(0x12000080u, 5, 6);
    irq_restore(o);
    CHECK("masked", r == 0x12000080u && reg[32] == 5 && reg[33] == 6, "%08lx", (unsigned long)r);
    CHECK("in_thread", !in_exc, "%u register accesses inside the exception", in_exc);
    stop = 1; thd_join(t, 0);
    CHECK("other_thread_ran", ticks > 0, "0");
    printf("HWTRAPTEST DONE %d\n", fails);
    return fails;
}
