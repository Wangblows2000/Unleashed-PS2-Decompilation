/* Host test of src/mem/dc_csdmemo.c (CSD find-by-name memo over bsearch, func_0067B5B0): the PS2 range is mapped at its
 * real addresses; name tables ({char *name, ...} sorted, 8- and 12-byte elements, duplicates, some unsorted) and keys
 * live there. Every lookup through the memo is compared with a direct search (the original's bisection, its own
 * implementation here). Tables are rewritten in place after their block is "freed" (dc_csdmemo_freed), all of them at
 * "layouts"; keys come in fresh buffers each time (same bytes, other address). Also: other comparators, tables
 * outside the heap block, long keys, null keys, empty tables, tables in the CSD arena (memoised too). Then the scene map
 * memo and the native CsdmProject_GetSceneByKey (map_test below).
 * make -C tests/mem csdmemo_host */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <sys/mman.h>
#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define S(a) ((char *)(uintptr_t)(a))
int func_00288FC0(uint32_t a, uint32_t b) { return strcmp(S(W(a)), S(W(b))); }
int func_00288FB0(uint32_t a, uint32_t b) { return strcmp(S(W(a)), S(W(b))); }
static int cmp_other(uint32_t a, uint32_t b) { return (int)(W(a) - W(b)); }
static uint32_t reals;
/* the original (func_0067B5B0): lo 0, hi n; mid (lo + hi) >> 1; < 0 -> hi = mid, > 0 -> lo = mid + 1, 0 -> found */
static uint32_t search(uint32_t key, uint32_t base, uint32_t n, uint32_t size, uint32_t cmp) {
    uint32_t lo = 0, hi = n;
    if (!n || !size) return 0;
    while (lo < hi) {
        uint32_t mid = (lo + hi) >> 1, e = base + mid * size;
        int c = ((int (*)(uint32_t, uint32_t))(uintptr_t)cmp)(key, e);
        if (c < 0) hi = mid; else if (c > 0) lo = mid + 1; else return e;
    }
    return 0;
}
uint32_t __real_func_0067B5B0(uint32_t key, uint32_t base, uint32_t n, uint32_t size, uint32_t cmp, uint32_t t1,
                              uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17,
                              float f18, float f19) {
    reals++;
    return search(key, base, n, size, cmp);
}
uint32_t __wrap_func_0067B5B0(uint32_t key, uint32_t base, uint32_t n, uint32_t size, uint32_t cmp);
void dc_csdmemo_freed(uint32_t lo, uint32_t hi);
void dc_csdmemo_report(void);
#include "../../src/mem/dc_csdmemo.c"
static uint32_t rnd(void);
/* invariant: every address a valid entry dies by is in its slot, and that slot is in the chain of the address's piece */
static int ix_in(uint32_t s, uint32_t a) {
    uint32_t n = 0;
    if (ix_at[s] != a) return 0;
    for (uint32_t c = ix_head[(a >> IX_SH) & (IX_N - 1u)]; c && n <= IX_S; c = ix_next[c - 1u], n++) if (c == s + 1u) return 1;
    return 0;
}
static int tr_in(uint32_t a) { int n = 0; for (uint32_t s = IX_T0; s < IX_S; s++) n += ix_at[s] == a && ix_in(s, a); return n == 1; }   /* one slot a tree */
static long ix_inv(void) {
    long bad = 0;
    for (uint32_t i = 0; pk && i < CSDM_PN; i++)
        if (pk[i].valid) bad += !tr_in(pk[i].tree) + !ix_in(i * 2u, pk[i].lb) + !ix_in(i * 2u + 1u, pk[i].ub);
    for (uint32_t i = 0; mm && i < CSDM_MN; i++) {
        mm_ent *e = &mm[i]; const uint32_t s = (CSDM_PN + i) * 2u;
        if (!e->valid) continue;
        bad += !tr_in(e->tree) + ((e->has & 1) && !ix_in(s, e->lb)) + ((e->has & 2) && !ix_in(s + 1u, e->ub));
    }
    for (uint32_t i = 0; cm && i < CSDM_N; i++) bad += cm[i].valid && !ix_in((CSDM_PN + CSDM_MN) * 2u + i, cm[i].base);
    if (bad) printf("FAIL chains: %ld memoised addresses not in their chain\n", bad);
    return bad;
}

/* ---- scene map (i21): lower / upper bound walks memoised per (tree, name, element count) ----
 * Trees live in the mapped range with the original's 32-bit layout: node {l, r, parent, name} (the bounds read l, r,
 * name at +0, +4, +0xC), tree {count, root, ...} with end() = tree + 4. The reference walks below are the decomp
 * s25_func_00285930 / s25_func_002859A0 bodies. Modifications: hooked insert (RbTree_InsertNode wrap) and erase
 * (func_00285CC0 wrap), plus unhooked ones (another instantiation): a lone erase or insert, a clear, a tree header
 * freed and reused; every removed node is freed through dc_csdmemo_freed (game heap free) and its address reused. */
static uint32_t mreals;
static uint32_t ref_bound(uint32_t tree, const char *nm, int ub) {
    uint32_t x = W(tree + 4), y = tree + 4;
    while (x) {
        int go_left = ub ? strcmp(nm, S(W(x + 12))) < 0 : !(strcmp(S(W(x + 12)), nm) < 0);
        if (go_left) { y = x; x = W(x); } else x = W(x + 4);
    }
    return y;
}
void __real_func_00285930(uint32_t out, uint32_t tree, uint32_t key) { mreals++; W(out) = ref_bound(tree, S(W(key)), 0); }
void __real_func_002859A0(uint32_t out, uint32_t tree, uint32_t key) { mreals++; W(out) = ref_bound(tree, S(W(key)), 1); }
/* GetSceneByKey's pointer: a node's reference block at node+0x14 (or none), its count at +8; func_00286560 recorded */
static uint32_t rc[16], nrc;
void CSDLIB_RCPtrAbs_Construct(uint32_t p) { W(p) = 0xC0DE0001u; W(p + 4) = 0; }
void CsdmRCPtr_Assign(uint32_t t, uint32_t o) { if (W(o + 4)) { W(t + 4) = W(o + 4); W(W(t + 4) + 8)++; } }
void func_00286560(uint32_t p, uint32_t v) { if (nrc < 12) { rc[nrc++] = 3; rc[nrc++] = p; rc[nrc++] = v; rc[nrc++] = W(p); } }
static uint32_t greals;
void __real_CsdmProject_GetSceneByKey(uint32_t ret, uint32_t m, uint32_t key) {   /* the decomp body */
    static uint32_t k, a, b;
    greals++; k = key;
    __wrap_func_002859A0((uint32_t)(uintptr_t)&a, m + 0x10, (uint32_t)(uintptr_t)&k);
    __wrap_func_00285930((uint32_t)(uintptr_t)&b, m + 0x10, (uint32_t)(uintptr_t)&k);
    CSDLIB_RCPtrAbs_Construct(ret); W(ret) = 0x00850390u;
    if (b != a) CsdmRCPtr_Assign(ret, b + 0x10); else func_00286560(ret, 0);
}
/* the four questions' originals (decomp bodies) and the functions they call: every call noted (function, arguments) */
static uint32_t qn[16], nqn;
#define NOTE(a, b, c) (qn[nqn++ & 15] = (a), qn[nqn++ & 15] = (b), qn[nqn++ & 15] = (c))
int func_00286EE0(uint32_t o) { NOTE(1, o, 0); return (int)W(o + 4); }
int func_00286FA0(uint32_t o, uint32_t x) { NOTE(2, o, x); return (int)x - 2; }
void func_00287DA0(uint32_t o, uint32_t v) { NOTE(3, o, v); }
void func_000D1620(uint32_t p, float r, float g, float b, float a) {
    uint32_t o = W(p + 4) ? W(W(p + 4)) : 0;
    if (o) NOTE(4, o, (uint32_t)(r * 1000 + g * 100 + b * 10 + a));
}
static uint32_t qobj(uint32_t m, uint32_t key) {   /* the object, by the walk */
    uint32_t lb = ref_bound(m + 0x10, S(key), 0), rf = lb != ref_bound(m + 0x10, S(key), 1) ? W(lb + 0x14) : 0;
    return rf ? W(rf) : 0;
}
int __real_func_002173B0(uint32_t s, uint32_t k) { uint32_t o = qobj(W(s), k); return !o || W(o + 0xB0); }
int __real_func_00217440(uint32_t s, uint32_t k, uint32_t x) {
    uint32_t o = qobj(W(s), k);
    if (!o) return 0;
    int v = func_00286EE0(o);
    return x ? v == func_00286FA0(o, x) : v < 0;
}
void __real_func_002178B0(uint32_t s, uint32_t k) { uint32_t o = qobj(W(s), k); if (o) func_00287DA0(o, 1); }
void __real_func_002191E0(uint32_t s, uint32_t k, float p, float q, float r, float t) {
    static uint32_t a[2], f;
    f = qobj(W(s), k); a[1] = (uint32_t)(uintptr_t)&f; func_000D1620((uint32_t)(uintptr_t)a, p, q, r, t);
}
static uint32_t nfree[4096], nnfree, nbump = 0x01000000u;   /* node area [0x1000000, 0x1200000), 16-byte nodes + reference */
static uint32_t node_new(void) { if (nnfree) return nfree[--nnfree]; uint32_t n = nbump; nbump += 32;
    W(n + 0x14) = (n >> 5) % 8 ? 0x01BC0000u + ((n >> 5) % 1024) * 16 : 0; return n; }
static void node_free(uint32_t n) { dc_csdmemo_freed(n, n + 16); memset(S(n), 0xA5, 16); if (nnfree < 4096) nfree[nnfree++] = n; }
static void bst_insert(uint32_t tree, uint32_t name) {   /* insert_equal: after the equal keys */
    uint32_t z = node_new(), p = 0, x = W(tree + 4);
    W(z) = 0; W(z + 4) = 0; W(z + 12) = name;
    while (x) { p = x; x = strcmp(S(name), S(W(x + 12))) < 0 ? W(x) : W(x + 4); }
    W(z + 8) = p;
    if (!p) W(tree + 4) = z; else if (strcmp(S(name), S(W(p + 12))) < 0) W(p) = z; else W(p + 4) = z;
    W(tree) += 1;
}
static void transplant(uint32_t tree, uint32_t u, uint32_t v) {
    uint32_t p = W(u + 8);
    if (!p) W(tree + 4) = v; else if (W(p) == u) W(p) = v; else W(p + 4) = v;
    if (v) W(v + 8) = p;
}
static void bst_erase(uint32_t tree, uint32_t z) {
    if (!W(z)) transplant(tree, z, W(z + 4));
    else if (!W(z + 4)) transplant(tree, z, W(z));
    else {
        uint32_t y = W(z + 4);
        while (W(y)) y = W(y);
        if (W(y + 8) != z) { transplant(tree, y, W(y + 4)); W(y + 4) = W(z + 4); W(W(y + 4) + 8) = y; }
        transplant(tree, z, y); W(y) = W(z); W(W(y) + 8) = y;
    }
    W(tree) -= 1;
    node_free(z);
}
uint32_t __real_RbTree_InsertNode_U32KeyScenePtr2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0,
                                                  uint32_t t1, uint32_t t2, uint32_t t3, float f12, float f13,
                                                  float f14, float f15, float f16, float f17, float f18, float f19) {
    bst_insert(a0, a1);   /* test convention: a0 tree, a1 name */
    return 0;
}
void __real_func_00285CC0(uint32_t t, uint32_t it, uint32_t a2, uint32_t a3) { bst_erase(t, it); }
void __real_func_00285E60(uint32_t t, uint32_t it, uint32_t a2, uint32_t a3) { bst_erase(t, it); }
static void clear_nodes(uint32_t x) { if (!x) return; clear_nodes(W(x)); clear_nodes(W(x + 4)); node_free(x); }
static uint32_t nth_node(uint32_t x, uint32_t *k) {   /* in-order k-th node */
    if (!x) return 0;
    uint32_t r = nth_node(W(x), k);
    if (r) return r;
    if ((*k)-- == 0) return x;
    return nth_node(W(x + 4), k);
}
#define MT 6
static int map_test(long iters) {
    uint32_t names = 0x01300000u;   /* name strings: one copy per vocabulary entry, stable */
    char nm[64];
    for (int v = 0; v < 120; v++) {
        if (v % 23 == 22) { memset(nm, 'n', 40); nm[40] = 0; }   /* long name: walked as is */
        else sprintf(nm, "%s_%d", (const char *[]){ "hud_ring", "hud_score", "hud_time", "life", "gauge", "boost", "map",
                                                    "pause", "msg", "result" }[v % 10], v / 10);
        strcpy(S(names + v * 64), nm);
    }
    uint32_t tree[MT];
    for (int t = 0; t < MT; t++) { tree[t] = 0x01200000u + t * 0x100; memset(S(tree[t]), 0, 16); }
    tree[MT - 1] = 0x00950000u; memset(S(tree[MT - 1]), 0, 16);   /* outside the heap block: walked */
    tree[MT - 2] = CA_VA + 0x80000u; memset(S(tree[MT - 2]), 0, 16);  /* in the CSD arena: memoised */
    /* GetSceneByKey keys: constant name pointers (the HUD's .rodata names), a second copy of every name at other
     * pointers, and in-place rewrites of a key (same pointer, other bytes: must miss) */
    const uint32_t kp0 = 0x00820000u, kp1 = 0x01D10000u;   /* the first ones in the game's data (found by pointer), the others by their text */
    for (int v = 0; v < 120; v++) { strcpy(S(kp0 + v * 64), S(names + v * 64)); strcpy(S(kp1 + v * 64), S(names + v * 64)); }
    for (uint32_t i = 0; i < 1024; i++) {
        uint32_t o = 0x01B00000u + i * 0xC0;
        W(0x01BC0000u + i * 16) = i % 7 ? o : 0; W(o + 4) = i % 5 - 2; W(o + 0xB0) = i % 3 == 0;
    }
    long gq = 0, gfails = 0, arena_hits = 0, qq = 0, qfails = 0;
    long fails = 0, q = 0, found = 0;
    /* unhooked changes are lone events (the memo's assumption: a count-neutral pair of unhooked changes, e.g. an insert
     * then an erase of another node, is invisible to the count check): one per tree until a hooked change flushes */
    uint8_t unh[MT] = { 0 };
    for (long it = 0; it < iters; it++) {
        uint32_t r = rnd() % 10000, t = rnd() % MT, tr = tree[t];
        if (it % 1000 == 0 && ix_inv()) fails++;
        if (r < 40) {                                             /* hooked insert */
            if (W(tr) < 200) { __wrap_RbTree_InsertNode_U32KeyScenePtr2(tr, names + (rnd() % 120) * 64, 0, 0, 0, 0, 0, 0,
                                                                       0, 0, 0, 0, 0, 0, 0, 0); memset(unh, 0, sizeof unh); }
            continue;
        }
        if (r < 60) {                                             /* hooked erase of a random element */
            uint32_t k = W(tr) ? rnd() % W(tr) : 0, n = W(tr) ? nth_node(W(tr + 4), &k) : 0;
            if (n) { if (r & 1) __wrap_func_00285CC0(tr, n, 0, 0); else __wrap_func_00285E60(tr, n, 0, 0); memset(unh, 0, sizeof unh); }
            continue;
        }
        if (r < 73 && unh[t]) continue;
        if (r < 73) unh[t] = 1;
        if (r < 66) {                                             /* unhooked lone erase (other instantiation) */
            uint32_t k = W(tr) ? rnd() % W(tr) : 0, n = W(tr) ? nth_node(W(tr + 4), &k) : 0;
            if (n) bst_erase(tr, n);
            continue;
        }
        if (r < 72) { if (W(tr) < 200) bst_insert(tr, names + (rnd() % 120) * 64); continue; }   /* unhooked lone insert */
        if (r < 73) { clear_nodes(W(tr + 4)); W(tr + 4) = 0; W(tr) = 0; continue; }           /* clear, unhooked */
        if (r < 74 && t < MT - 1) {                               /* project destroyed, header block reused */
            clear_nodes(W(tr + 4)); dc_csdmemo_freed(tr - 0x10, tr + 0x40); memset(S(tr), 0, 16); unh[t] = 0;
            continue;
        }
        if (r < 80) {                                             /* a key rewritten in place, or put back */
            uint32_t v = rnd() % 12, o = (r & 1) ? v : rnd() % 120;
            strcpy(S(kp0 + v * 64), S(names + o * 64));
            continue;
        }
        if (r < 2500) {                                           /* GetSceneByKey through either name */
            uint32_t v = (r % 5) ? rnd() % 12 : rnd() % 120, kp = ((r >> 3) & 3) ? kp0 + v * 64 : kp1 + v * 64;
            uint32_t ret = 0x01BE0000u + (uint32_t)(it % 64) * 16, h0 = ps.hits;
            const uint32_t lb0 = ref_bound(tr, S(kp), 0), hit = lb0 != ref_bound(tr, S(kp), 1), rf = hit ? W(lb0 + 0x14) : 0;
            const uint32_t c0 = rf ? W(rf + 8) : 0;
            nrc = 0; W(ret) = W(ret + 4) = 0xDEADBEEFu;
            if (r & 4) __wrap_CsdmProject_GetSceneByKey(ret, tr - 0x10, kp); else __wrap_func_002843D0(ret, tr - 0x10, kp);
            if (t == MT - 2) arena_hits += ps.hits != h0;
            gq++;
            if ((W(ret) != 0x00850390u || W(ret + 4) != rf || (rf && W(rf + 8) != c0 + 1) || nrc != (hit ? 0u : 4u) ||
                 (!hit && (rc[0] != 3 || rc[1] != ret || rc[2] || rc[3] != 0x00850390u))) && gfails++ < 10)
                printf("SCENE FAIL it %ld tree %u key '%s' at %08x: %08x %08x count %u, expected ref %08x count %u, %u notes\n",
                       it, t, S(kp), kp, W(ret), W(ret + 4), rf ? W(rf + 8) : 0, rf, c0 + 1, nrc);
            {   /* the same name through one of the four questions, against the original body */
                static uint32_t own; uint32_t e[16], ne = 0, x = rnd() % 4, w = rnd() % 4, s = 0x01BD8000u; int a = 0, b = 0;
                own = rf ? W(rf + 8) : 0; W(s) = rnd() % 16 ? tr - 0x10 : 0;
                for (int z = 0; z < 2; z++) {
                    memset(qn, 0, sizeof qn); nqn = 0;
                    if (z && !W(s)) a = w == 0;   /* no project: hidden, no motion, nothing done */
                    else if (w == 0) a = z ? __real_func_002173B0(s, kp) : __wrap_func_002173B0(s, kp);
                    else if (w == 1) a = z ? __real_func_00217440(s, kp, x) : __wrap_func_00217440(s, kp, x);
                    else if (w == 2) { if (z) __real_func_002178B0(s, kp); else __wrap_func_002178B0(s, kp); }
                    else { if (z) __real_func_002191E0(s, kp, x, 2, 3, 4); else __wrap_func_002191E0(s, kp, x, 2, 3, 4); }
                    if (!z) { b = a; a = 0; memcpy(e, qn, sizeof e); ne = nqn; }
                }
                qq++;
                if ((a != b || ne != nqn || memcmp(e, qn, sizeof e) || (rf && W(rf + 8) != own)) && qfails++ < 10)
                    printf("QUESTION FAIL it %ld %u '%s': %d %u, original %d %u\n", it, w, S(kp), b, ne, a, nqn);
            }
            continue;
        }
        uint32_t v = (r % 5) ? rnd() % 12 : rnd() % 120;           /* a hot set of names, all of them now and then */
        uint32_t kb = 0x01C00000u + (uint32_t)(it % 4096) * 64, key = kb + 60;   /* fresh name copy each time */
        strcpy(S(kb), S(names + v * 64));
        W(key) = kb;
        uint32_t out = 0x01BF0000u, ub = rnd() & 1;
        if (ub) __wrap_func_002859A0(out, tr, key); else __wrap_func_00285930(out, tr, key);
        uint32_t a = W(out), b = ref_bound(tr, S(kb), ub);
        q++; found += b != tr + 4;
        if (a != b && fails++ < 10)
            printf("MAP FAIL it %ld tree %u %s '%s': memo %08x, walk %08x\n", it, t, ub ? "upper" : "lower", S(kb), a, b);
    }
    dc_csdmemo_report();
    printf("csdmemo_host scene map: %ld bounds (%ld not end), %u walks, %s (%ld mismatches)\n", q, found, mreals,
           fails ? "FAIL" : "PASS", fails);
    {   /* eight names one after the other in one buffer: the second round finds them all */
        const uint32_t tr = tree[0], kb = 0x01D18000u; uint32_t h = 0;
        if (!W(tr)) bst_insert(tr, names);
        mm_flush();
        for (int z = 0; z < 2; z++) { h = ps.hits; for (int v = 0; v < 8; v++) { uint32_t ref; strcpy(S(kb), S(names + v * 64)); pk_look(tr - 0x10, kb, &ref); } }
        if (ps.hits - h != 8) { printf("SCENE FAIL names in one buffer: %u of 8 found again\n", ps.hits - h); gfails++; }
    }
    printf("csdmemo_host scene key: %ld GetSceneByKey (%u original, %ld arena hits), %s (%ld mismatches)\n", gq, greals,
           arena_hits, gfails || arena_hits < 1000 || ps.hits * 20 < (uint32_t)gq ? "FAIL" : "PASS", gfails);
    printf("csdmemo_host scene questions: %ld, %s (%ld mismatches)\n", qq, qfails ? "FAIL" : "PASS", qfails);
    return fails != 0 || gfails != 0 || qfails != 0 || arena_hits < 1000 || ps.hits * 20 < (uint32_t)gq;
}

/* GetSceneByKey after a project is destroyed and another one is built at the same header address with the same element
 * count (inserts not through the hooked insert): the header free must drop the old answers */
static int free_test(void) {
    const uint32_t tr = 0x01200700u, nm = 0x01310000u, kp = 0x01D20000u, ret = 0x01BD0000u;
    int bad = 0;
    strcpy(S(nm), "alpha"); strcpy(S(nm + 16), "beta"); strcpy(S(nm + 32), "gamma"); strcpy(S(nm + 48), "delta");
    strcpy(S(kp), "gamma");
    memset(S(tr), 0, 16); bst_insert(tr, nm); bst_insert(tr, nm + 16);
    for (int i = 0; i < 3; i++) {
        nrc = 0; __wrap_CsdmProject_GetSceneByKey(ret, tr - 0x10, kp);
        bad += nrc != 4 || W(ret + 4);   /* absent */
    }
    clear_nodes(W(tr + 4)); dc_csdmemo_freed(tr - 0x10, tr + 0x40); memset(S(tr), 0, 16);
    bst_insert(tr, nm + 32); bst_insert(tr, nm + 48);   /* same address, same count, now holds the key */
    for (int i = 0; i < 3; i++) {
        nrc = 0; __wrap_CsdmProject_GetSceneByKey(ret, tr - 0x10, kp);
        bad += nrc != 0 || W(ret + 4) != W(ref_bound(tr, "gamma", 0) + 0x14);
    }
    printf("csdmemo_host scene key after a header free: %s\n", bad ? "FAIL" : "PASS");
    return bad != 0;
}
static uint32_t rs = 12345;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
#define NT 24
static struct { uint32_t base, n, size, blk_lo, blk_hi, sorted; } tb[NT];
static uint32_t keyp = 0x01C00000u;   /* key buffers (names live in their table's block, after the table) */
static void mkname(char *b, uint32_t v) {
    static const char *w[] = { "ring", "score", "time", "life", "speed", "gauge", "bg", "icon", "num", "pos", "mc_", "txt" };
    sprintf(b, "%s_%u", w[v % 12], v % 97);
}
static void build(int t) {   /* table t in its block: sorted names (some duplicates); 1 in 8 left unsorted */
    uint32_t n = tb[t].n, sz = tb[t].size, b = tb[t].base, strp = b + 0x1000;
    for (uint32_t i = 0; i < n; i++) {
        char nm[40]; mkname(nm, rnd() % 400);
        uint32_t len = (uint32_t)strlen(nm) + 1;
        memcpy(S(strp), nm, len);
        W(b + i * sz) = strp; strp += len;
        W(b + i * sz + 4) = i;
        if (sz == 12) W(b + i * sz + 8) = ~i;
    }
    tb[t].sorted = rnd() % 8 != 0;
    if (tb[t].sorted) {   /* qsort over 32-bit elements: copy through a host array */
        uint8_t *tmp = malloc(n * sz);
        memcpy(tmp, S(b), n * sz);
        /* sort by name: elements carry 32-bit name pointers in the mapped range */
        for (uint32_t i = 1; i < n; i++)
            for (uint32_t j = i; j && strcmp(S(W((uintptr_t)(tmp + (j - 1) * sz))), S(W((uintptr_t)(tmp + j * sz)))) > 0; j--) {
                uint8_t x[12]; memcpy(x, tmp + j * sz, sz); memcpy(tmp + j * sz, tmp + (j - 1) * sz, sz); memcpy(tmp + (j - 1) * sz, x, sz);
            }
        memcpy(S(b), tmp, n * sz);
        free(tmp);
    }
}
/* the chains alone: random addresses set and taken out of random slots, random ranges freed (byte ends, 1 B to 60 KiB, now
 * and then everything): exactly the entries with an address inside die, exactly those slots are emptied */
#define NTR (CSDM_PN + CSDM_MN)   /* entries with a tree */
static uint32_t ent(uint32_t s) { return s < NTR * 2u ? s / 2u : s - NTR; }
static uint8_t *ent_valid(uint32_t e) { return e < CSDM_PN ? &pk[e].valid : e < NTR ? &mm[e - CSDM_PN].valid : &cm[e - NTR].valid; }
static int piece_test(void) {
    static uint32_t ad[IX_T0], tr[NTR], T[IX_TN], tree[24]; static uint8_t v[NTR + CSDM_N]; long bad = 0, hits = 0, frees = 0, evict = 0; uint32_t turn = 0;
    pk = calloc(CSDM_PN, sizeof *pk); mm = calloc(CSDM_MN, sizeof *mm); cm = calloc(CSDM_N, sizeof *cm);
    for (uint32_t i = 0; i < 24; i++) tree[i] = i < 12 ? 0x00B12300u + i * 0x50u : 0x00A00000u + (((uint32_t)rand() * 32768u + (uint32_t)rand()) & 0x3FFFCu);
    for (uint32_t t = 0; t < 400000; t++) {
        const uint32_t s = (uint32_t)rand() % IX_T0;
        if (rand() % 8) { ix_set(s, ad[s] = 0x00A00000u + (((uint32_t)rand() * 32768u + (uint32_t)rand()) & 0x3FFFCu)); *ent_valid(ent(s)) = v[ent(s)] = 1; }
        else { ix_off(s); ad[s] = 0; }
        if (rand() % 3 == 0) {   /* an entry of one of 24 trees, 16 of them kept */
            const uint32_t x = (uint32_t)rand() % NTR, a = tree[(uint32_t)rand() % (rand() % 16 ? 14 : 24)]; uint32_t k = 0;
            while (k < IX_TN && T[k] != a) k++;
            if (k == IX_TN) { k = turn++ % IX_TN; for (uint32_t i = 0; T[k] && i < NTR; i++) if (tr[i] == T[k]) evict += v[i], v[i] = 0; T[k] = a; }
            if (x < CSDM_PN) pk[x].tree = a; else mm[x - CSDM_PN].tree = a;
            *ent_valid(x) = v[x] = 1; tr[x] = a; ix_tree(a);
        }
        if (rand() % 4) continue;
        uint32_t n = 1u + ((uint32_t)rand() % (rand() & 1 ? 700u : 61440u)), lo = (rand() % 8 ? ad[(uint32_t)rand() % IX_T0] : tree[(uint32_t)rand() % 24]) - (uint32_t)rand() % (n + 600u), hi = lo + n;
        if (lo > 0x01000000u) lo = 0x00A00000u, hi = lo + n;
        if (rand() % 1000 == 0) { lo = 0; hi = 0xFFFFFFFFu; }
        for (uint32_t i = 0; i < IX_T0; i++) if (ad[i] && ad[i] >= lo && ad[i] < hi) { ad[i] = 0; hits++; v[ent(i)] = 0; }
        for (uint32_t k = 0; k < IX_TN; k++) if (T[k] && T[k] >= lo && T[k] < hi) { hits++; for (uint32_t i = 0; i < NTR; i++) if (tr[i] == T[k]) v[i] = 0; T[k] = 0; }
        dc_csdmemo_freed(lo, hi); frees++;
        for (uint32_t i = 0; i < IX_T0; i++) bad += ix_at[i] != ad[i] || (ad[i] && !ix_in(i, ad[i]));
        for (uint32_t k = 0; k < IX_TN; k++) bad += ix_at[IX_T0 + k] != T[k] || (T[k] && !tr_in(T[k]));
        for (uint32_t i = 0; i < NTR + CSDM_N; i++) bad += *ent_valid(i) != v[i];
    }
    dc_csdmemo_freed(0, 0xFFFFFFFFu);
    for (uint32_t i = 0; i < IX_N; i++) bad += ix_head[i] != 0;
    free(pk); free(mm); free(cm); pk = 0; mm = 0; cm = 0;
    memset(&cs, 0, sizeof cs); memset(&ms, 0, sizeof ms); memset(&ps, 0, sizeof ps);
    printf("csdmemo_host chains: %ld frees, %ld addresses inside, %ld entries of trees put out, %ld wrong: %s\n", frees, hits, evict, bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
int main(void) {
    if (piece_test()) return 1;
    if (mmap((void *)0x00800000, 0x01800000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) != (void *)0x00800000) return 2;
    W(BLK_BASE) = 0x00A00000u; W(BLK_SIZE) = 0x01400000u;   /* heap block [0xA00000, 0x1E00000) */
    for (int t = 0; t < NT; t++) {
        tb[t].n = t % 6 == 5 ? 0 : 1 + rnd() % 300; tb[t].size = t % 3 ? 8 : 12;
        tb[t].base = t == NT - 1 ? 0x00900000u : 0x00A00000u + (uint32_t)t * 0x10000u;   /* last: outside the block */
        if (t == 1 || t == 2) tb[t].base = CA_VA + (uint32_t)t * 0x20000u;   /* two hot tables in the CSD arena */
        tb[t].blk_lo = tb[t].base - 0x40; tb[t].blk_hi = tb[t].base + 0x8000;
        build(t);
    }
    long fails = 0, q = 0, found = 0, gapf = 0, gaps = 0;
    for (long it = 0; it < 3000000; it++) {
        uint32_t r = rnd() % 10000;
        if (it % 1000 == 0 && ix_inv()) fails++;
        if (r >= 9000) {   /* frees between the table blocks (other heap traffic) drop nothing */
            int t = rnd() % (NT - 1);
            uint32_t lo = tb[t].base + 0x9000u + (rnd() % 0x6000u & ~15u), s0 = cs.inval;
            dc_csdmemo_freed(lo, lo + 0x40u + (rnd() % 0x800u));
            gapf++; gaps += cs.inval != s0;
            continue;
        }
        if (r < 3) {                                            /* free + rebuild one table's block */
            int t = rnd() % NT;
            dc_csdmemo_freed(tb[t].blk_lo, tb[t].blk_hi);
            if (rnd() % 2) tb[t].n = 1 + rnd() % 300;
            build(t);
            continue;
        }
        if (r == 3) { dc_csdmemo_freed(0, 0xFFFFFFFFu); for (int t = 0; t < NT; t++) build(t); continue; }   /* layout */
        int t = rnd() % (r % 5 ? 6 : NT);                        /* a few hot tables, all others now and then */
        char nm[64];
        if (r % 97 == 0) { memset(nm, 'x', 50); nm[50] = 0; }     /* long key: not memoised */
        else mkname(nm, rnd() % (r % 3 ? 40 : 400));             /* hot names repeat */
        uint32_t kb = keyp + (uint32_t)(it % 4096) * 64, key = kb + 48;   /* fresh buffer each time */
        strcpy(S(kb), nm);
        W(key) = r % 211 == 0 ? 0 : kb; W(key + 4) = 0xFFFFFFFFu;
        uint32_t cmp = r % 53 == 0 ? (uint32_t)(uintptr_t)cmp_other : r % 2 ? (uint32_t)(uintptr_t)func_00288FC0 : (uint32_t)(uintptr_t)func_00288FB0;
        if (!W(key) && cmp != (uint32_t)(uintptr_t)cmp_other) W(key) = kb;   /* null keys only where the memo checks them */
        uint32_t a = __wrap_func_0067B5B0(key, tb[t].base, tb[t].n, tb[t].size, cmp);
        uint32_t b = cmp == (uint32_t)(uintptr_t)cmp_other ? a : search(key, tb[t].base, tb[t].n, tb[t].size, cmp);
        q++; found += b != 0;
        if (a != b) { if (fails++ < 10) printf("FAIL it %ld table %d key '%s': memo %08x, search %08x\n", it, t, nm, a, b); }
    }
    dc_csdmemo_report();
    printf("csdmemo_host: %ld lookups (%ld found), %u original searches, %s (%ld mismatches)\n", q, found, reals,
           fails ? "FAIL" : "PASS", fails);
    {   /* an arena table is memoised: the second lookup of a key hits */
        uint32_t kb = keyp, key = kb + 48, h0 = cs.hits;
        strcpy(S(kb), S(W(tb[1].base))); W(key) = kb;
        if (tb[1].n) {
            __wrap_func_0067B5B0(key, tb[1].base, tb[1].n, tb[1].size, (uint32_t)(uintptr_t)func_00288FC0);
            __wrap_func_0067B5B0(key, tb[1].base, tb[1].n, tb[1].size, (uint32_t)(uintptr_t)func_00288FC0);
        }
        if (tb[1].n && cs.hits == h0) { printf("csdmemo_host: FAIL arena table not memoised\n"); fails++; }
    }
    printf("csdmemo_host: %ld frees between the tables, %ld dropped an entry: %s\n", gapf, gaps, gaps ? "FAIL" : "PASS");
    if (gaps) fails++;
    int r = map_test(3000000) | free_test() | (fails != 0);
#ifndef DC_DIAG
    if (cs.mism || ms.mism || ps.mism) { printf("csdmemo_host: FAIL checked hits mismatched\n"); r = 1; }
#endif
    return r;
}
