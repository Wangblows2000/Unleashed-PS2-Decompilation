/* SQTable::Rehash(bool force) -- original 0x0014B130 (Squirrel 2.x sqtable.cpp, AllocNodes inlined three times)
 *
 * Readable C replacement for the MIPS asm fallback src/asm/asm_m08_func_0014B130.cpp (decomp tree untouched;
 * tools/gamelink.py prefers this file for the address). Defines the same symbol, func_0014B130.
 *
 * Behaviour: oldsize = max(_numofnodes, 4). Grow to 2*oldsize when _usednodes >= oldsize - oldsize/4; shrink to
 * oldsize/2 when _usednodes <= oldsize/4 and oldsize > 4; otherwise reallocate at oldsize only if `force`, else
 * return untouched. AllocNodes: n*0x14 bytes from the game allocator (0x0013EAD0), every node {val=null, key=null,
 * next=0}, _numofnodes = n, _firstfree = last node. Then _usednodes = 0, every old node with a non-null key is
 * re-inserted with NewSlot (0x0014B7D0), the old nodes are destructed (key released, then val released; the
 * objects are not reset) and the old array is freed with __dla__FPv_thunk(old, oldsize*0x14).
 *
 * Note: oldsize is clamped to 4 before the old array is walked, as in the original (a table with fewer than 4
 * nodes would be read past its end; Squirrel never creates one).
 *
 * Verification: ports/dreamcast/tests/asm_c (host differential test vs the tools/mips2c.py translation; see
 * SQTable_NewSlot_0014B7D0.cpp). Deviations: none intended. The original's null-allocation path (placement-new
 * null check whose delay-slot store writes address 0x10) is reproduced as the same faulting store. */
#include "common.h"
#include <string.h>

typedef unsigned long dc_uptr;   /* host-neutral pointer<->u32 (32-bit on SH-4) */
enum {
    OT_NULL = 0x01000001, OT_INTEGER = 0x05000002, OT_FLOAT = 0x05000004, OT_BOOL = 0x01000008,
    OT_STRING = 0x08000010, SQOBJECT_REF_COUNTED = 0x08000000
};
struct SQObject { u32 type; u32 val; };           /* val: integer / float bits / 32-bit object pointer */
struct SQHashNode { SQObject val; SQObject key; u32 next; };
struct SQTable { u8 pad[0x1C]; u32 firstfree; u32 nodes; s32 numofnodes; s32 usednodes; };
template <class T> static inline T *P(u32 a) { return (T *)(dc_uptr)a; }
static inline u32 A(const void *p) { return (u32)(dc_uptr)p; }

typedef u32 (*MIPS_FN_I)(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void *mips_resolve(u32 addr);
extern "C" volatile u32 dc_trace[32];
extern "C" volatile u32 dc_trace_i;
extern "C" u32 func_0013EAD0(u32 size);                        /* SQ_MALLOC -> game allocator */
extern "C" void __dla__FPv_thunk(u32 p, u32 size);             /* SQ_FREE (0x0013EB70) */
extern "C" u32 func_0014B7D0(SQTable *t, const SQObject *key, const SQObject *val);   /* SQTable::NewSlot */

/* SQRefCounted::Release through the original vtable (slot word +0xC), same dispatch as translated code */
static inline void sq_release(u32 obj) {
    u32 *o = P<u32>(obj);
    if (--o[1] == 0) ((MIPS_FN_I)mips_resolve(P<u32>(o[0])[3]))(obj, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

/* SQTable::AllocNodes(nSize) as inlined into Rehash */
static void alloc_nodes(SQTable *t, s32 n) {
    u32 nodes = func_0013EAD0((u32)n * sizeof(SQHashNode));
    for (s32 i = 0; i < n; i++) {
        u32 a = nodes + (u32)i * sizeof(SQHashNode);   /* u32 math: the placement-new null check must survive -O */
        if (a == 0) { *(volatile u32 *)(dc_uptr)0x10 = 0; continue; }   /* original null-check slot store */
        SQHashNode *nd = P<SQHashNode>(a);
        nd->val.type = OT_NULL; nd->val.val = 0;
        nd->key.type = OT_NULL; nd->key.val = 0;
        nd->next = 0;
    }
    t->numofnodes = n;
    t->nodes = nodes;
    t->firstfree = nodes + (u32)(t->numofnodes - 1) * sizeof(SQHashNode);
}

extern "C" void func_0014B130(SQTable *t, u32 force) {
    dc_trace[dc_trace_i++ & 31] = 0x0014B130u;
    s32 oldsize = t->numofnodes;
    if (oldsize < 4) oldsize = 4;
    u32 nold_a = t->nodes;
    SQHashNode *nold = P<SQHashNode>(nold_a);
    s32 nelems = t->usednodes;
    if (nelems >= oldsize - oldsize / 4) alloc_nodes(t, oldsize * 2);
    else if (nelems <= oldsize / 4 && oldsize > 4) alloc_nodes(t, oldsize / 2);
    else if (force) alloc_nodes(t, oldsize);
    else return;

    t->usednodes = 0;
    for (s32 i = 0; i < oldsize; i++) {
        SQHashNode *old = &nold[i];
        if (old->key.type != OT_NULL) func_0014B7D0(t, &old->key, &old->val);
    }
    for (s32 k = 0; k < oldsize; k++) {   /* ~_HashNode(): key, then val */
        u32 a = nold_a + (u32)k * sizeof(SQHashNode);   /* u32 math: keep the original null checks */
        if (a == 0) continue;
        SQHashNode *old = P<SQHashNode>(a);
        if (a + 8 != 0 && (old->key.type & SQOBJECT_REF_COUNTED)) sq_release(old->key.val);
        if (old->val.type & SQOBJECT_REF_COUNTED) sq_release(old->val.val);
    }
    __dla__FPv_thunk(nold_a, (u32)oldsize * sizeof(SQHashNode));
}
