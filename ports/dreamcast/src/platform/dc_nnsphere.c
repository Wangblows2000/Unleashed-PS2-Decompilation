/* Resident copy of what the object tests read of a model file (dc_nnsphere.h). Model files are demand-paged (dc_vmem.c): the sphere test of
 * a model outside the view brought its 64 KB page back in, from texture memory or from the disc, for 16 bytes.
 *
 * Filled where the game binds a file: func_0029E220 (every NN object class) and func_00108680 (effect models) relocate the file and hand out
 * its object, so its page is in memory then. No object reaches a test without one of the two. A release needs no hook: a file loaded into the
 * memory of a released one is relocated by its first bind, and that drops every entry in its memory first. A later bind of the same file finds
 * its entry. An entry pushed out (the NS_WAYS newest of a set stay) means: read the file, as before.
 * Host tests: tests/asm_c/test_nncull.sh (every verdict, the file unreadable), tests/asm_c/test_chipdraw.sh. */
#include <string.h>
#include "dc_nnsphere.h"
#include "dc_occl.h"

#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define NS_ROOTS 40u

uint32_t dc_ns_key[NS_SETS][NS_WAYS] __attribute__((aligned(32)));
float dc_ns_sph[NS_SETS][NS_WAYS][4] __attribute__((aligned(32)));
static uint32_t ns_root[NS_ROOTS][28] __attribute__((aligned(32)));
static uint32_t ns_rkey[NS_ROOTS] __attribute__((aligned(32)));   /* the object of each, 0: none */
static uint32_t ns_next;

uint32_t dc_ns_root(uint32_t obj) {
    for (uint32_t i = 0; i < NS_ROOTS; i++) if (ns_rkey[i] == obj) return (uint32_t)(uintptr_t)ns_root[i];
    return 0;
}

/* a file just relocated: nothing is left of what its memory held before */
static void ns_purge(uint32_t from, uint32_t size) {
    for (uint32_t s = 0; s < NS_SETS; s++) for (uint32_t w = 0; w < NS_WAYS; w++) if ((dc_ns_key[s][w] >> 9 << 2) - from < size) dc_ns_key[s][w] = 0;
    for (uint32_t i = 0; i < NS_ROOTS; i++) if (ns_rkey[i] - from < size) ns_rkey[i] = 0;
    dc_occl_purge(from, size);
}
static void ns_bind(uint32_t obj) {
    if (obj - 4u >= 0x01FFFFFCu || (obj & 3u)) return;
    uint32_t *const key = dc_ns_key[ns_set(obj)];
    float (*const sph)[4] = dc_ns_sph[ns_set(obj)];
    uint32_t w = 0;
    while (w < NS_WAYS && (key[w] ^ obj << 7) >= 0x200u) w++;
    if (w < NS_WAYS && (!(key[w] & NS_MOVED) || dc_ns_root(obj))) return;
    dc_occl_bind(obj);
    if (w == NS_WAYS) for (w = 0; w < NS_WAYS - 1 && key[w]; w++) {}   /* a free place, or the oldest one's */
    for (; w; w--) { key[w] = key[w - 1]; memcpy(sph[w], sph[w - 1], 16); }

    uint32_t n = W(obj + 0x38), sub = W(obj + 0x3C), f = n ? 0 : NS_EMPTY;
    for (; n; n--, sub += 0x14) {
        const uint32_t ty = W(sub);
        if (ty & 0x100u) f |= ty & 7u;
        if (ty & 0x200u) f |= (ty & 7u) << 3;
    }
    const uint32_t t = W(obj + 0x30);
    if ((W(t) & 0xBu) != 0xBu) {
        f |= NS_MOVED;
        if (!dc_ns_root(obj)) {
            uint32_t i = 0;
            while (i < NS_ROOTS && ns_rkey[i]) i++;
            if (i == NS_ROOTS) { i = ns_next; ns_next = (ns_next + 1) % NS_ROOTS; }
            memcpy(ns_root[i], (const void *)(uintptr_t)t, 0x70);
            ns_rkey[i] = obj;
        }
    }
    key[0] = obj << 7 | f;
    memcpy(sph[0], (const void *)(uintptr_t)obj, 16);
}

void __real_func_0029E220(uint32_t, uint32_t, uint32_t);
void __wrap_func_0029E220(uint32_t obj, uint32_t list, uint32_t file) {
    const uint32_t rel = (obj || list) && W(file) == 0x4649534Eu ? W(file + 0x14) : 0;
    if (rel && W(file + rel + 0xC) != 0x23456789u) ns_purge(file, rel);   /* not relocated yet: just loaded */
    __real_func_0029E220(obj, list, file);
    if (obj) ns_bind(W(obj));
}
void __real_func_00108680(uint32_t, uint32_t, uint32_t);
void __wrap_func_00108680(uint32_t obj, uint32_t list, uint32_t file) {   /* relocates at every call: one bind a load */
    if (obj && W(file) == 0x4649534Eu) ns_purge(file, W(file + 0x14));
    __real_func_00108680(obj, list, file);
    if (obj) ns_bind(W(obj));
}

#if defined(__sh__) && !defined(DC_NOSTATS)
#include <stdio.h>
#include <arch/irq.h>
#include "../mem/dc_vmem.h"
static struct { uint32_t hit, miss, seen, diff, obj, what; } ns_st;
/* [va, va + n) without a page-in: 0 when it is out, or on two pages */
static const void *ns_peek(uint32_t va, uint32_t n) {
    uint32_t pa;
    if ((va & 0xFFFFu) + n > 0x10000u || dc_vm_anon_peek(va, &pa) != 1) return 0;
    return (const void *)(uintptr_t)(pa | 0x80000000u);
}
void dc_ns_check(uint32_t obj, const float *sph) {
    if (!sph) { ns_st.miss++; return; }
    if (ns_st.hit++ & 7u) return;
    const int irq = irq_disable();   /* no eviction between the look and the compare */
    const uint32_t *o = ns_peek(obj, 0x40);
    if (o) {
        const uint32_t root = dc_ns_root(obj);
        const uint32_t *t = root ? ns_peek(o[12], 0x70) : 0;   /* its flags: those the test reads (the game sets others) */
        const uint32_t bad = memcmp(o, sph, 16) ? 1 : t && (((*t ^ W(root)) & 0xF0Bu) || memcmp(t + 3, (const void *)(uintptr_t)(root + 12), 0x64)) ? 2 : 0;
        ns_st.seen++;
        if (bad) { ns_st.diff++; ns_st.obj = obj; ns_st.what = bad; }
    }
    irq_restore(irq);
}
void dc_ns_report(void) {
    printf("GFX: model spheres: %lu tests without the file, %lu with; compared with a resident file %lu, different %lu (last %08lx, %s)\n",
           (unsigned long)ns_st.hit, (unsigned long)ns_st.miss, (unsigned long)ns_st.seen, (unsigned long)ns_st.diff, (unsigned long)ns_st.obj,
           ns_st.what == 2 ? "root" : ns_st.what ? "sphere" : "none");
}
#endif
