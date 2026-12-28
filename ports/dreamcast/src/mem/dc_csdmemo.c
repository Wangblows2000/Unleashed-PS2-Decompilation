/* CSD (UI library) find-by-name memo: bsearch (func_0067B5B0) over the CSD name tables with the string comparators.
 *
 * The CSD library finds scenes / nodes / casts by name with bsearch over sorted {char *name, ...} tables
 * (func_00289090 recursive node find, func_00289AB0, func_002892A0, func_00289640, func_00289450 path find; comparators
 * func_00288FC0 / func_00288FB0 = strcmp(*a, *b), every comparison a computed call). Each probe reads a table entry
 * and its name string, scattered over the project data in the game heap: g55 hot-page faults at strcmp + the
 * comparator are 37 of 356 in DR, 42+ of 452 at night (CSD pages 0x015c/0x015d/0x016d; strcmp's callers are not in
 * the fault data: PROF builds print them, "PROF SC" lines, src/prof/dc_prof.c). Lookups the game repeats every frame
 * (HUD elements by name) return the same element each time.
 *
 * Here: calls with those comparators whose table lies in the game heap block are memoised, keyed by (table, count,
 * element size, comparator, the key string's bytes). A hit returns the element the original search returned for that
 * key and table; a miss runs the original (func_0067B5B0, unchanged) and stores its result. Entries die when the
 * heap block holding the table is freed (src/mem/dc_heaprel.c free wraps, block and pool frees) and at every heap
 * layout (func_000D61D0). Assumption: a CSD table and its name strings do not change while their block is allocated
 * (loaded project data). Checked: 1 hit in 64 also runs the original search and compares; a mismatch returns the
 * original's result, prints "csdmemo: MISMATCH" and turns the memo off for good. DIAG=1 builds check every hit (and
 * keep the memo on, counting). Counts: "csdmemo:" after the "heaprel:" line, and in PROF windows.
 * Other comparators, tables outside the heap block and keys of CSDM_KL or more bytes go to the original unchanged.
 * Cost: 128 entries x 68 B = 8.5 KiB KOS heap (calloc at the first lookup; none: original searches).
 * dc_csdmemo_freed runs on every game heap free (block and pool frees): the addresses an entry dies by are kept in short
 * chains by 256-byte piece (ix below), so a free looks only at the addresses in its own pieces.
 * i21: the scene multimap walks of CsdmProject_GetSceneByKey are memoised too (section below).
 * gamecut 2: tables and trees in the CSD arena (src/mem/dc_csdarena.h, never paged, TEMP's lifetime) are memoised like
 * those in the heap block; CsdmProject_GetSceneByKey is native with one probe per call keyed by the name pointer. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include "dc_csdarena.h"

#define BLK_BASE 0x00872C7Cu   /* game heap block base / size (gp-0x52F4 / -0x52F0) */
#define BLK_SIZE 0x00872C80u
#define RD(a)    (*(volatile uint32_t *)(uintptr_t)(a))
#define CSDM_N   128u          /* entries: 64 sets x 2 ways */
#define CSDM_KL  40u           /* key bytes kept (incl. NUL) */
typedef struct { uint32_t base, n, size, cmp, res, use; uint8_t len, valid; char key[CSDM_KL]; } cm_ent;
static cm_ent *cm;
static int cm_state;           /* 0 not yet, 1 on, -1 off (no memory, or a checked hit mismatched) */
#ifdef DC_DIAG
#define CM_CHECK(h) 1                  /* every hit */
#else
#define CM_CHECK(h) (((h) & 63u) == 0)   /* 1 hit in 64 */
#endif
static uint32_t cm_clock;
/* bytes from a to the end of the memoised range holding it (the game heap block or the CSD arena); 0 = outside */
static inline uint32_t cm_room(uint32_t a) {
    uint32_t hb = RD(BLK_BASE), hs = RD(BLK_SIZE);
    if (a - hb < hs) return hs - (a - hb);
    if (a - CA_VA < CA_SIZE) return CA_SIZE - (a - CA_VA);
    return 0;
}
static struct { uint32_t calls, str, hits, miss, stores, skip, inval, chk, mism, frees; } cs;
/* The addresses entries die by (bsearch table starts, scene map tree headers and returned nodes), each in the slot that
 * belongs to its entry, chained by 256-byte piece of memory (address bits 8-15). A free walks the chains of the pieces it
 * touches and compares the addresses themselves; one of more than IX_SPAN pieces goes through all slots. The slot of an
 * entry that was dropped otherwise stays until the entry is filled again or its memory is freed. A scene map's tree is shared
 * by many entries (98 in one late Chun-nan image) and has one slot for all of them (ix_tree). */
#define CSDM_PN 128u           /* scene key entries: 32 sets x 4 ways (a night update makes ~94 lookups; with 2 ways one
                                * in three missed, 97,832 of 300,001) */
#define CSDM_MN 64u            /* scene map entries: 32 sets x 2 ways */
#define IX_PK(e, k) ((uint32_t)((e) - pk) * 2u + (k))                    /* k: 0 lower, 1 upper */
#define IX_MM(e, k) (CSDM_PN * 2u + (uint32_t)((e) - mm) * 2u + (k))
#define IX_CM(e)    ((CSDM_PN + CSDM_MN) * 2u + (uint32_t)((e) - cm))
#define IX_T0   ((CSDM_PN + CSDM_MN) * 2u + CSDM_N)
#define IX_TN   16u            /* trees; a 17th takes the place of the one that came first, whose entries go */
#define IX_K0   (IX_T0 + IX_TN)
#define IX_KN   36u            /* casts of the night gauges' marks: 2 rows x 6 marks x 3 scenes (src/game/asm_c/pips.h) */
#define IX_S    (IX_K0 + IX_KN)
#define IX_SH   8u
#define IX_N    256u
#define IX_SPAN 128u
static uint32_t ix_at[IX_S];                        /* 0: slot not in a chain */
static uint16_t ix_head[IX_N], ix_next[IX_S];       /* slot + 1, 0 ends the chain */
static void ix_off(uint32_t s) {
    if (!ix_at[s]) return;
    uint16_t *p = &ix_head[(ix_at[s] >> IX_SH) & (IX_N - 1u)];
    while (*p != s + 1u) p = &ix_next[*p - 1u];
    *p = ix_next[s]; ix_at[s] = 0;
}
static void ix_set(uint32_t s, uint32_t a) {
    if (ix_at[s] == a) return;
    ix_off(s);
    if (!a) return;
    uint16_t *h = &ix_head[(a >> IX_SH) & (IX_N - 1u)];
    ix_at[s] = a; ix_next[s] = *h; *h = (uint16_t)(s + 1u);
}
static void tr_drop(uint32_t a);
static void ix_tree(uint32_t a) {
    static uint32_t turn;
    for (uint32_t c = ix_head[(a >> IX_SH) & (IX_N - 1u)]; c; c = ix_next[c - 1u])
        if (c > IX_T0 && c <= IX_K0 && ix_at[c - 1u] == a) return;
    const uint32_t s = IX_T0 + turn++ % IX_TN, o = ix_at[s];
    if (o) tr_drop(o);
    ix_set(s, a);
}

extern int func_00288FC0();
extern int func_00288FB0();
extern uint32_t __real_func_0067B5B0(uint32_t key, uint32_t base, uint32_t n, uint32_t size, uint32_t cmp, uint32_t t1,
                                     uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16,
                                     float f17, float f18, float f19);
static int cm_strcmp_cmp(uint32_t c) {
    return c == (uint32_t)(uintptr_t)func_00288FC0 || c == (uint32_t)(uintptr_t)func_00288FB0 || c == 0x00288FC0u ||
           c == 0x00288FB0u;
}
static uint32_t cm_hash(const char *k, uint32_t len, uint32_t base) {
    uint32_t h = 2166136261u ^ base;
    for (uint32_t i = 0; i < len; i++) h = (h ^ (uint8_t)k[i]) * 16777619u;
    return h;
}
/* five arguments, as its C callers pass them: with t1..t3 declared the compiler kept a value of its own in t3's stack slot,
 * which is the caller's memory (tools/audit/argslots.py) */
uint32_t __wrap_func_0067B5B0(uint32_t key, uint32_t base, uint32_t n, uint32_t size, uint32_t cmp) {
#define REAL() __real_func_0067B5B0(key, base, n, size, cmp, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    cs.calls++;
    if (!cm_strcmp_cmp(cmp)) return REAL();
    cs.str++;
    uint32_t room = cm_room(base);
    if (!key || !n || !size || !room || n > room / size) { cs.skip++; return REAL(); }
    if (!cm_state) {
        cm = calloc(CSDM_N, sizeof *cm);
        cm_state = cm ? 1 : -1;
        if (!cm) printf("csdmemo: no memory, original searches\n");
    }
    if (cm_state < 0) return REAL();
    const char *k = (const char *)(uintptr_t)RD(key);       /* the comparators compare *key: its name */
    uint32_t len = 0;
    if (!k) { cs.skip++; return REAL(); }
    while (len < CSDM_KL && k[len]) len++;
    if (len == CSDM_KL) { cs.skip++; return REAL(); }
    uint32_t h = cm_hash(k, len, base), set = (h % (CSDM_N / 2)) * 2;
    for (uint32_t w = 0; w < 2; w++) {
        cm_ent *e = &cm[set + w];
        if (e->valid && e->base == base && e->n == n && e->size == size && e->cmp == cmp && e->len == len &&
            !memcmp(e->key, k, len)) {
            e->use = ++cm_clock; cs.hits++;
            if (!CM_CHECK(cs.hits)) return e->res;
            cs.chk++;
            uint32_t r = REAL();
            if (r != e->res) {
                if (cs.mism++ < 16)
                    printf("csdmemo: MISMATCH key '%s' table %08lx n %lu: memo %08lx, search %08lx\n", e->key,
                           (unsigned long)base, (unsigned long)n, (unsigned long)e->res, (unsigned long)r);
#ifndef DC_DIAG
                cm_state = -1;
                printf("csdmemo: off, original searches from here\n");
#endif
            }
            return r;
        }
    }
    cs.miss++;
    uint32_t r = REAL();
    cm_ent *e = &cm[set + (cm[set].valid && (!cm[set + 1].valid || cm[set + 1].use < cm[set].use))];
    e->base = base; e->n = n; e->size = size; e->cmp = cmp; e->res = r; e->len = (uint8_t)len; e->use = ++cm_clock;
    memcpy(e->key, k, len); e->key[len] = 0; e->valid = 1; cs.stores++;
    ix_set(IX_CM(e), base);
    return r;
#undef REAL
}
/* ---- CSD scene map: lower_bound / upper_bound by scene name (i21) ----
 * CsdmProject_GetSceneByKey (0x2843D0; ~35 HUD helpers at 0x217340-0x219810 call it with a scene name, per frame)
 * and the scene erase func_00284A20 run equal_range on the project's scene multimap at project+0x10: func_002859A0
 * (upper_bound) then func_00285930 (lower_bound), each a root-to-leaf walk with strcmp on every node's name: nodes
 * and names are scattered over the game heap (g55 night: func_002859A0+10 and strcmp+22 among the top fault PCs).
 * Memo: (tree, name bytes) -> the node each walk returned, valid while the tree's element count (tree+0, ETree.size)
 * is the one stored with it. Insert / erase change the count; on top of that every insert through the tree's node
 * insert (RbTree_InsertNode_U32KeyScenePtr2, 0x285FD0) and every erase (func_00285CC0 / func_00285E60) drops all
 * map entries, and a game heap free of the tree header or of a returned node drops the entries holding it
 * (dc_csdmemo_freed). An erase only changes the bounds that returned the erased node, and that node is freed.
 * Checked like the bsearch memo: 1 hit in 64 (DIAG: every hit) also walks and compares; a mismatch returns the walk's
 * node and turns this memo off for good. Trees outside the game heap block and names of CSDM_ML or more bytes walk. */
#define CSDM_ML 32u            /* name bytes kept (incl. NUL) */
typedef struct { uint32_t tree, cnt, lb, ub, use; uint8_t has, len, valid, pad; char key[CSDM_ML]; } mm_ent;
static mm_ent *mm;
static int mm_state;           /* 0 not yet, 1 on, -1 off */
static uint32_t mm_clock;
static struct { uint32_t calls, hits, miss, skip, inval, flush, chk, mism; } ms;
extern void __real_func_00285930(uint32_t out, uint32_t tree, uint32_t key);
extern void __real_func_002859A0(uint32_t out, uint32_t tree, uint32_t key);
static void pk_flush(void);
static void ck_flush(void);
static void mm_flush(void) {   /* the tree changed: every entry goes (inserts / erases are load-time events) */
    pk_flush(); ck_flush();
    if (mm_state <= 0) return;
    for (uint32_t i = 0; i < CSDM_MN; i++) mm[i].valid = 0;
    ms.flush++;
}
static void mm_bound(uint32_t out, uint32_t tree, uint32_t key, int ub) {
    void (*real)(uint32_t, uint32_t, uint32_t) = ub ? __real_func_002859A0 : __real_func_00285930;
    uint32_t len = 0;
    ms.calls++;
    if (mm_state < 0 || !out || !cm_room(tree)) { ms.skip++; real(out, tree, key); return; }
    if (!mm_state) {
        mm = calloc(CSDM_MN, sizeof *mm);
        mm_state = mm ? 1 : -1;
        if (!mm) { real(out, tree, key); return; }
    }
    const char *k = key ? (const char *)(uintptr_t)RD(key) : 0;
    if (!k) { ms.skip++; real(out, tree, key); return; }
    while (len < CSDM_ML && k[len]) len++;
    if (len == CSDM_ML) { ms.skip++; real(out, tree, key); return; }
    uint32_t cnt = RD(tree), set = (cm_hash(k, len, tree) % (CSDM_MN / 2)) * 2, bit = ub ? 2u : 1u;
    mm_ent *e = 0;
    for (uint32_t w = 0; w < 2 && !e; w++) {
        mm_ent *x = &mm[set + w];
        if (x->valid && x->tree == tree && x->len == len && !memcmp(x->key, k, len)) e = x;
    }
    if (e && e->cnt == cnt && (e->has & bit)) {
        uint32_t r = ub ? e->ub : e->lb;
        e->use = ++mm_clock; ms.hits++;
        if (CM_CHECK(ms.hits)) {
            static uint32_t w;   /* static: a 32-bit address on the host test too; game code is single-threaded */
            ms.chk++;
            real((uint32_t)(uintptr_t)&w, tree, key);
            if (w != r) {
                if (ms.mism++ < 16)
                    printf("csdmemo: MISMATCH scene '%s' tree %08lx %s: memo %08lx, walk %08lx\n", e->key,
                           (unsigned long)tree, ub ? "upper" : "lower", (unsigned long)r, (unsigned long)w);
#ifndef DC_DIAG
                mm_state = -1;
                printf("csdmemo: scene map off, walks from here\n");
#endif
                r = w;
            }
        }
        *(volatile uint32_t *)(uintptr_t)out = r;
        return;
    }
    ms.miss++;
    real(out, tree, key);
    uint32_t r = *(volatile uint32_t *)(uintptr_t)out;
    if (!e || e->cnt != cnt) {   /* new entry, or the count moved: start it over */
        if (!e) e = &mm[set + (mm[set].valid && (!mm[set + 1].valid || mm[set + 1].use < mm[set].use))];
        e->tree = tree; e->cnt = cnt; e->has = 0; e->len = (uint8_t)len;
        memcpy(e->key, k, len); e->key[len] = 0; e->valid = 1;
        ix_tree(tree); ix_off(IX_MM(e, 0)); ix_off(IX_MM(e, 1));
    }
    if (ub) e->ub = r; else e->lb = r;
    ix_set(IX_MM(e, ub ? 1u : 0u), r);
    e->has |= bit; e->use = ++mm_clock;
}
void __wrap_func_00285930(uint32_t out, uint32_t tree, uint32_t key) { mm_bound(out, tree, key, 0); }
void __wrap_func_002859A0(uint32_t out, uint32_t tree, uint32_t key) { mm_bound(out, tree, key, 1); }
/* node insert (translated asm unit: universal 8 + 8 argument ABI) and the two erases (decomp: tree, iterator) */
extern uint32_t __real_RbTree_InsertNode_U32KeyScenePtr2(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                                         uint32_t, uint32_t, float, float, float, float, float, float,
                                                         float, float);
uint32_t __wrap_RbTree_InsertNode_U32KeyScenePtr2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0,
                                                  uint32_t t1, uint32_t t2, uint32_t t3, float f12, float f13,
                                                  float f14, float f15, float f16, float f17, float f18, float f19) {
    uint32_t r = __real_RbTree_InsertNode_U32KeyScenePtr2(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17,
                                                          f18, f19);
    mm_flush();
    return r;
}
extern void __real_func_00285CC0(uint32_t t, uint32_t it, uint32_t a2, uint32_t a3);
extern void __real_func_00285E60(uint32_t t, uint32_t it, uint32_t a2, uint32_t a3);
void __wrap_func_00285CC0(uint32_t t, uint32_t it, uint32_t a2, uint32_t a3) { mm_flush(); __real_func_00285CC0(t, it, a2, a3); }
void __wrap_func_00285E60(uint32_t t, uint32_t it, uint32_t a2, uint32_t a3) { mm_flush(); __real_func_00285E60(t, it, a2, a3); }
/* ---- CsdmProject_GetSceneByKey (0x2843D0, alias func_002843D0) native (gamecut 2) ----
 * Original (decomp src/gameplay/CsdmProject_GetSceneByKey_002843D0.cpp): k = key (the scene name pointer); upper_bound
 * 0x2859A0 then lower_bound 0x285930 on the project's scene map (project + 0x10) with &k; RCPtrAbs construct of the
 * result, its vptr word = 0x00850390, then CsdmRCPtr_Assign(ret, lower + 0x10) when lower != upper (found), else
 * func_00286560(ret, 0). The HUD helpers pass constant name pointers every frame, so the pair of bounds is memoised
 * per (tree, name pointer) in one probe: the set comes from a hash of the two pointers, a hit also needs the tree's
 * element count stored with it and the name's bytes equal to the stored copy up to its NUL (the same pointer with
 * other bytes misses). Inserts / erases (mm_flush), frees of the tree header or of a returned node, heap and arena
 * layouts drop entries as for the bound memo above; 1 hit in 64 (DIAG: every hit) walks both bounds again and a
 * mismatch turns this memo off for good. The pointer returned is filled in here (constructor + assign to an empty
 * pointer); func_00286560 is the decomp's. Trees outside the heap block
 * and the arena, null names, names of CSDM_ML or more bytes, and everything once off: the original function. */
#define CSDM_PW 4u
#define CSDM_LIT  0x00700000u   /* the game's own data, where its constant names lie */
#define CSDM_LITN 0x00180000u
typedef uint32_t __attribute__((may_alias)) pk_w;
/* nw: whole words in front of the word with the name's NUL, last: that word's bytes up to the NUL */
typedef struct { uint32_t tree, cnt, lb, ub, use, last; uint8_t valid, nw, pad[2]; char key[CSDM_ML]; } pk_ent;
static pk_ent *pk;
static uint32_t *pk_tag;      /* the entries' name pointers (or the sum of a name's text, pk_look), a set's four in one cache line (behind pk) */
static int pk_state;           /* 0 not yet, 1 on, -1 off */
static uint32_t pk_clock;
static struct { uint32_t calls, hits, miss, skip, inval, chk, mism; } ps;
extern void __real_CsdmProject_GetSceneByKey(uint32_t ret, uint32_t m, uint32_t key);
extern void func_00286560(uint32_t p, uint32_t v);
static void pk_flush(void) {
    if (pk_state <= 0) return;
    for (uint32_t i = 0; i < CSDM_PN; i++) pk[i].valid = 0;
}
static void pk_walk(uint32_t tree, uint32_t name, uint32_t *lb, uint32_t *ub) {   /* the original's two walks */
    static uint32_t k, o;   /* static: 32-bit addresses on the host test too; game code is single-threaded */
    k = name;
    __real_func_002859A0((uint32_t)(uintptr_t)&o, tree, (uint32_t)(uintptr_t)&k); *ub = o;
    __real_func_00285930((uint32_t)(uintptr_t)&o, tree, (uint32_t)(uintptr_t)&k); *lb = o;
}
/* the reference block of the scene named key (node + 0x14; 0: none) -> *ref, -> 2 found, 1 not in the map, 0 ask the original */
static uint32_t pk_look(uint32_t m, uint32_t key, uint32_t *ref) {
    const uint32_t tree = m + 0x10u;
    ps.calls++;
    if (pk_state < 0 || !key || !cm_room(tree)) { ps.skip++; return 0; }
    if (!pk_state) {
        pk_tag = memalign(32, CSDM_PN * (sizeof *pk_tag + sizeof *pk));
        pk_state = pk_tag ? 1 : -1;
        if (pk_tag) { memset(pk_tag, 0, CSDM_PN * (sizeof *pk_tag + sizeof *pk)); pk = (pk_ent *)(pk_tag + CSDM_PN); }
        if (!pk) return 0;
    }
    const char *k = (const char *)(uintptr_t)key;
    /* a name of the program's data stands for its text; one put together in a string object or on the stack ("ef_boost_cell0" + number) has
     * another pointer, or other bytes behind the same pointer, at every question: it goes by its text */
    uint32_t tag = key;
    if (key - CSDM_LIT >= CSDM_LITN) for (uint32_t i = 0; i < CSDM_ML && k[i]; i++) tag = (i ? tag * 31u : 0x80000000u) + (uint8_t)k[i];
    const uint32_t cnt = RD(tree), set = (((tree * 0x9E3779B1u) ^ (tag * 0x85EBCA77u)) >> 27) * CSDM_PW;
    uint32_t lb, ub;
    pk_ent *e = 0;
    for (uint32_t w = 0; w < CSDM_PW && !e; w++) {
        pk_ent *x = &pk[set + w];
        if (pk_tag[set + w] != tag) continue;
        if (x->valid && x->tree == tree && x->cnt == cnt) {
            uint32_t i = 0;
            if (!(key & 3u)) {   /* the name's bytes up to its NUL, by words */
                const pk_w *const a = (const pk_w *)x->key, *const b = (const pk_w *)k;
                while (i < x->nw && a[i] == b[i]) i++;
                if (i == x->nw && !((a[i] ^ b[i]) & x->last)) e = x;
            } else {
                while (x->key[i] == k[i] && k[i]) i++;   /* stored copy holds its NUL within CSDM_ML */
                if (x->key[i] == k[i]) e = x;
            }
        }
    }
    if (e) {
        lb = e->lb; ub = e->ub; e->use = ++pk_clock; ps.hits++;
        if (CM_CHECK(ps.hits)) {
            uint32_t wl, wu;
            ps.chk++;
            pk_walk(tree, key, &wl, &wu);
            if (wl != lb || wu != ub) {
                if (ps.mism++ < 16)
                    printf("csdmemo: MISMATCH scene key '%s' tree %08lx: memo %08lx/%08lx, walk %08lx/%08lx\n", e->key,
                           (unsigned long)tree, (unsigned long)lb, (unsigned long)ub, (unsigned long)wl,
                           (unsigned long)wu);
#ifndef DC_DIAG
                pk_state = -1;
                printf("csdmemo: scene key memo off, original from here\n");
#endif
                lb = wl; ub = wu;
            }
        }
    } else {
        uint32_t len = 0;
        ps.miss++;
        pk_walk(tree, key, &lb, &ub);
        while (len < CSDM_ML && k[len]) len++;
        if (len < CSDM_ML) {
            e = &pk[set];   /* a free way, else the one used longest ago */
            for (uint32_t w = 1; w < CSDM_PW && e->valid; w++)
                if (!pk[set + w].valid || pk[set + w].use < e->use) e = &pk[set + w];
            pk_tag[e - pk] = tag;
            e->tree = tree; e->cnt = cnt; e->lb = lb; e->ub = ub; e->use = ++pk_clock;
            memcpy(e->key, k, len); e->key[len] = 0; e->valid = 1;
            e->nw = (uint8_t)(len >> 2); e->last = 0xFFFFFFFFu >> (24u - 8u * (len & 3u));
            ix_tree(tree); ix_set(IX_PK(e, 0), lb); ix_set(IX_PK(e, 1), ub);
        }
    }
    if (lb == ub) { *ref = 0; return 1; }
    *ref = RD(lb + 0x14u);
    return 2;
}
static void pk_scene(uint32_t ret, uint32_t m, uint32_t key) {
    uint32_t ref;
    const uint32_t f = pk_look(m, key, &ref);
    if (!f) { __real_CsdmProject_GetSceneByKey(ret, m, key); return; }
    /* CSDLIB_RCPtrAbs_Construct (ret) and, for a scene found, CsdmRCPtr_Assign (ret, lower + 0x10) onto the new, empty
     * pointer: take the node's reference and count it */
    RD(ret) = 0x00850390u;   /* &D_00850390 */
    RD(ret + 4u) = ref;
    if (f == 1u) func_00286560(ret, 0);
    else if (ref) RD(ref + 8u)++;
}
void __wrap_CsdmProject_GetSceneByKey(uint32_t ret, uint32_t m, uint32_t key) { pk_scene(ret, m, key); }
void __wrap_func_002843D0(uint32_t ret, uint32_t m, uint32_t key) { pk_scene(ret, m, key); }
/* ---- the HUD's questions to a scene by name ----
 * func_002173B0 (hidden?), func_00217440 (motion?), func_002178B0 (stop), func_002191E0 (colour): each makes a counted
 * pointer with GetSceneByKey, uses its object and drops it. The map's node holds a count of its own, so the pair count + 1,
 * count - 1 never frees anything: the object is used straight from the node. Bodies: src/gameplay/s174_func_002173B0.cpp,
 * s60_func_00217440.cpp, s18_func_002178B0.cpp, s20_func_002191E0.cpp. pk_look says 0: the original function. */
extern int __real_func_002173B0(uint32_t s, uint32_t key);
extern int __real_func_00217440(uint32_t t, uint32_t key, uint32_t x);
extern void __real_func_002178B0(uint32_t o, uint32_t key);
extern void __real_func_002191E0(uint32_t o, uint32_t key, float p, float q, float r, float s);
extern int func_00286EE0(uint32_t scene);
extern int func_00286FA0(uint32_t scene, uint32_t name);
extern void func_00287DA0(uint32_t scene, uint32_t v);
extern void func_000D1620(uint32_t ptr, float r, float g, float b, float a);
int __wrap_func_002173B0(uint32_t s, uint32_t key) {
    const uint32_t m = RD(s);
    uint32_t ref, o;
    if (!m) return 1;
    if (!pk_look(m, key, &ref)) return __real_func_002173B0(s, key);
    return !ref || !(o = RD(ref)) || RD(o + 0xB0u) != 0;
}
int __wrap_func_00217440(uint32_t t, uint32_t key, uint32_t x) {
    const uint32_t m = RD(t);
    uint32_t ref, o;
    if (!m) return 0;
    if (!pk_look(m, key, &ref)) return __real_func_00217440(t, key, x);
    if (!ref || !(o = RD(ref))) return 0;
    const int s = func_00286EE0(o);
    return x ? s == func_00286FA0(o, x) : s < 0;
}
void __wrap_func_002178B0(uint32_t t, uint32_t key) {
    const uint32_t m = RD(t);
    uint32_t ref, o;
    if (!m) return;
    if (!pk_look(m, key, &ref)) { __real_func_002178B0(t, key); return; }
    if (ref && (o = RD(ref))) func_00287DA0(o, 1);
}
void __wrap_func_002191E0(uint32_t t, uint32_t key, float p, float q, float r, float s) {
    static uint32_t a[2];   /* static: a 32-bit address on the host test too; game code is single-threaded */
    const uint32_t m = RD(t);
    uint32_t ref;
    if (!m) return;
    if (!pk_look(m, key, &ref)) { __real_func_002191E0(t, key, p, q, r, s); return; }
    if (!ref || !RD(ref)) return;   /* func_000D1620 does nothing then */
    a[0] = 0x00850390u; a[1] = ref;
    func_000D1620((uint32_t)(uintptr_t)a, p, q, r, s);
}
/* ---- the cast of a node by names, kept by the caller's number i ----
 * What func_00218A70 (scene name, node name) finds: GetSceneByKey, the node's keys in the scene's name table (0x287900: scene + 0xC ->
 * count + 0x2C, table + 0x30 of { name, key, key }), the node in the scene's map (0x288430: scene + 0xD4, node { l, r, parent, key, key,
 * counted pointer }), its cast at + 0x34 (set by the node's constructor 0x281F80 alone). Kept as { project, cast }; 1 for the cast: the
 * table has no such name. Given up when the map's node (or that table) is freed, laid out again, or a scene comes or goes. 0: ask the
 * original, which makes a node on its first use. */
uint32_t dc_csd_kept[IX_KN][2];
static void ck_flush(void) { for (uint32_t i = 0; i < IX_KN; i++) dc_csd_kept[i][1] = 0; }
uint32_t dc_csd_keep(uint32_t i, uint32_t m, uint32_t scene, uint32_t name) {
    static uint32_t key[3];   /* static: a 32-bit address on the host test too; game code is single-threaded */
    uint32_t ref, o, t, n, e, by;
    if (pk_look(m, scene, &ref) != 2u || !ref || !(o = RD(ref)) || !(t = RD(o + 0xCu))) return 0;
    key[0] = name;
    const uint32_t r = __wrap_func_0067B5B0((uint32_t)(uintptr_t)key, RD(t + 0x30u), RD(t + 0x2Cu), 12u, (uint32_t)(uintptr_t)func_00288FB0);
    if (r && RD(r)) {
        const int32_t a = (int32_t)RD(r + 4u), b = (int32_t)RD(r + 8u);
        for (e = by = o + 0xD8u, n = RD(e); n;) {
            const int32_t x = (int32_t)RD(n + 0xCu);
            if (x == a ? (int32_t)RD(n + 0x10u) < b : x < a) n = RD(n + 4u); else { by = n; n = RD(n); }
        }
        if (by == e || (int32_t)RD(by + 0xCu) != a || (int32_t)RD(by + 0x10u) != b || !RD(by + 0x18u) || !(n = RD(RD(by + 0x18u)))) return 0;
        n = RD(n + 0x34u);
    } else { by = RD(t + 0x30u); n = 1; }
    if (!by || !cm_room(by)) return n;
    ix_set(IX_K0 + i, by);
    dc_csd_kept[i][0] = m; dc_csd_kept[i][1] = n;
    return n;
}
static void tr_drop(uint32_t a) {   /* every entry of the tree a dies */
    for (uint32_t i = 0; pk && i < CSDM_PN; i++) if (pk[i].valid && pk[i].tree == a) { pk[i].valid = 0; ps.inval++; }
    for (uint32_t i = 0; mm && i < CSDM_MN; i++) if (mm[i].valid && mm[i].tree == a) { mm[i].valid = 0; ms.inval++; }
}
/* the memory at address a behind slot s is gone: its entry dies */
static void ix_drop(uint32_t s, uint32_t a) {
    if (s >= IX_K0) { dc_csd_kept[s - IX_K0][1] = 0; return; }
    if (s >= IX_T0) { tr_drop(a); return; }
    if (s < CSDM_PN * 2u) { pk_ent *e = &pk[s / 2u]; ps.inval += e->valid; e->valid = 0; return; }
    s -= CSDM_PN * 2u;
    if (s < CSDM_MN * 2u) { mm_ent *e = &mm[s / 2u]; ms.inval += e->valid; e->valid = 0; return; }
    s -= CSDM_MN * 2u;
    cs.inval += cm[s].valid; cm[s].valid = 0;
}
/* Heap memory [lo, hi) was freed (or laid out again): entries whose table starts inside it die; scene map entries
 * whose tree header or returned node lies inside it die. */
extern uint32_t dc_hkachunk_live __attribute__((weak));   /* decoded animation blocks (src/platform/dc_hkachunk.c) */
extern void dc_hkachunk_freed(uint32_t lo, uint32_t hi) __attribute__((weak));
void dc_csdmemo_freed(uint32_t lo, uint32_t hi) {
    if (&dc_hkachunk_live && dc_hkachunk_live) dc_hkachunk_freed(lo, hi);
    if (hi <= lo) return;
    cs.frees++;
    uint32_t g = lo >> IX_SH;
    const uint32_t e = (hi - 1u) >> IX_SH;
    if (e - g >= IX_SPAN) {
        for (uint32_t s = 0; s < IX_S; s++)
            if (ix_at[s] && ix_at[s] - lo < hi - lo) { const uint32_t a = ix_at[s]; ix_off(s); ix_drop(s, a); }
        return;
    }
    for (; g <= e; g++)
        for (uint16_t *p = &ix_head[g & (IX_N - 1u)]; *p;) {
            const uint32_t s = *p - 1u;
            if (ix_at[s] - lo < hi - lo) { const uint32_t a = ix_at[s]; *p = ix_next[s]; ix_at[s] = 0; ix_drop(s, a); }
            else p = &ix_next[s];
        }
}
void dc_csdmemo_report(void) {
    printf("csdmemo: %s; bsearch %lu calls, %lu by name: %lu hits, %lu misses, %lu not memoised, %lu dropped by frees; "
           "%lu hits checked, %lu mismatches; frees %lu\n", cm_state > 0 ? "on" : cm_state ? "off" : "idle",
           (unsigned long)cs.calls, (unsigned long)cs.str, (unsigned long)cs.hits, (unsigned long)cs.miss,
           (unsigned long)cs.skip, (unsigned long)cs.inval, (unsigned long)cs.chk, (unsigned long)cs.mism,
           (unsigned long)cs.frees);
    printf("csdmemo: scene map %s; %lu bounds: %lu hits, %lu misses, %lu walked as is, %lu dropped by frees, %lu flushes "
           "(insert / erase); %lu hits checked, %lu mismatches\n", mm_state > 0 ? "on" : mm_state ? "off" : "idle",
           (unsigned long)ms.calls, (unsigned long)ms.hits, (unsigned long)ms.miss, (unsigned long)ms.skip,
           (unsigned long)ms.inval, (unsigned long)ms.flush, (unsigned long)ms.chk, (unsigned long)ms.mism);
    printf("csdmemo: scene key %s; %lu lookups: %lu hits, %lu misses, %lu original, %lu dropped by frees; %lu hits "
           "checked, %lu mismatches\n", pk_state > 0 ? "on" : pk_state ? "off" : "idle", (unsigned long)ps.calls,
           (unsigned long)ps.hits, (unsigned long)ps.miss, (unsigned long)ps.skip, (unsigned long)ps.inval,
           (unsigned long)ps.chk, (unsigned long)ps.mism);
}
