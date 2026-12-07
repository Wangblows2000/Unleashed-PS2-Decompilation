/* SQTable::NewSlot(const SQObjectPtr &key, const SQObjectPtr &val) -- original 0x0014B7D0 (Squirrel 2.x sqtable.cpp)
 *
 * Readable C replacement for the MIPS asm fallback src/asm/asm_func_0014B7D0.cpp (the decomp tree stays untouched;
 * tools/gamelink.py prefers this file for the address). Defines the same symbol, func_0014B7D0.
 *
 * Behaviour: insert or overwrite `key` in the open hash table (Lua-style chained scatter table with a free-node
 * cursor). Existing key: assign the value, return 0. New key: place it at its main position (moving a colliding
 * node that is not in its own main position to the free node), then scan _firstfree downwards for the next free
 * node; when the scan reaches _nodes[0] the table is rehashed (Rehash(true), 0x0014B130) and the insert retried
 * recursively. Return 1 for a new key (or the retried call's result).
 *
 * Layouts (from the asm): SQTable +0x1C _firstfree, +0x20 _nodes, +0x24 _numofnodes, +0x28 _usednodes;
 * _HashNode (0x14 bytes) {val +0, key +8, next +0x10}; SQObject {type, value}; SQRefCounted {vptr, _uiRef};
 * Release() = MW vtable word +0xC; SQString::_hash at +0x18; _null_ = D_00872DC0 (gp-0x51B0).
 *
 * Verification: ports/dreamcast/tests/asm_c (host differential test against the tools/mips2c.py translation of
 * the original asm: random NewSlot/Remove/Rehash sequences, collisions, growth/shrink, all key types; memory image,
 * return values, callee call logs and dc_trace entries compared after every operation).
 * Deviations: none intended. Same evaluation/store order for refcounted assignments (addref new, then release
 * old), same float->int key hash (truncating conversion, as the translated code), same unchecked chain walks
 * (a corrupt chain loops forever exactly like the original). Frame/stack usage differs (no MIPS frame). */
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
extern "C" SQObject D_00872DC0;                   /* _null_ */
extern "C" void func_0014B130(SQTable *t, u32 force);   /* SQTable::Rehash */

/* SQRefCounted::Release through the original vtable (slot word +0xC), same dispatch as translated code */
static inline void sq_release(u32 obj) {
    u32 *o = P<u32>(obj);
    if (--o[1] == 0) ((MIPS_FN_I)mips_resolve(P<u32>(o[0])[3]))(obj, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
/* SQObjectPtr::operator=: value then type stored, addref the new object, then release the old one */
static inline void sq_assign(SQObject *dst, const SQObject *src) {
    u32 oldval = dst->val, oldtype = dst->type;
    dst->val = src->val;
    dst->type = src->type;
    if (dst->type & SQOBJECT_REF_COUNTED) P<u32>(dst->val)[1]++;
    if (oldtype & SQOBJECT_REF_COUNTED) sq_release(oldval);
}
/* SQTable::HashObj */
static inline u32 sq_hash(u32 type, u32 val) {
    switch (type) {
    case OT_INTEGER: return val;
    case OT_BOOL: return val;
    case OT_FLOAT: { f32 f; memcpy(&f, &val, 4); return (u32)(s32)f; }
    case OT_STRING: return P<u32>(val)[0x18 / 4];   /* SQString::_hash */
    default: return (u32)((s32)val >> 3);
    }
}

extern "C" u32 func_0014B7D0(SQTable *t, const SQObject *key, const SQObject *val) {
    dc_trace[dc_trace_i++ & 31] = 0x0014B7D0u;
    SQHashNode *nodes = P<SQHashNode>(t->nodes);
    u32 mask = (u32)(t->numofnodes - 1);
    u32 ktype = key->type;
    SQHashNode *mp = &nodes[sq_hash(ktype, key->val) & mask];

    /* _Get: walk the chain from the main position */
    u32 kval = key->val;
    SQHashNode *n = mp;
    do {
        if (n->key.val == kval && n->key.type == ktype) break;
        n = P<SQHashNode>(n->next);
    } while (n);
    if (n) { sq_assign(&n->val, val); return 0; }

    if (mp->key.type != OT_NULL) {                  /* main position taken */
        SQHashNode *f = P<SQHashNode>(t->firstfree);
        SQHashNode *othern = &nodes[sq_hash(mp->key.type, mp->key.val) & mask];
        if (mp > f && othern != mp) {
            /* colliding node is out of its main position: move it to the free node */
            while (P<SQHashNode>(othern->next) != mp) othern = P<SQHashNode>(othern->next);
            othern->next = A(f);
            sq_assign(&f->key, &mp->key);
            sq_assign(&f->val, &mp->val);
            f->next = mp->next;
            sq_assign(&mp->key, &D_00872DC0);
            sq_assign(&mp->val, &D_00872DC0);
            mp->next = 0;
        } else {
            /* new key goes into the free node, chained after its main position */
            f->next = mp->next;
            mp->next = A(f);
            mp = f;
        }
    }
    sq_assign(&mp->key, key);

    for (;;) {
        SQHashNode *ff = P<SQHashNode>(t->firstfree);
        if (ff->key.type == OT_NULL && ff->next == 0) {
            sq_assign(&mp->val, val);
            t->usednodes++;
            return 1;
        }
        if (A(ff) == t->nodes) break;
        t->firstfree = A(ff) - sizeof(SQHashNode);
    }
    func_0014B130(t, 1);
    return func_0014B7D0(t, key, val);
}
