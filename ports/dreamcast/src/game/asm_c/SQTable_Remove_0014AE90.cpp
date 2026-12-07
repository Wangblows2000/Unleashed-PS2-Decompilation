/* SQTable::Remove(const SQObjectPtr &key) -- original 0x0014AE90 (Squirrel 2.x sqtable.cpp)
 *
 * Readable C replacement for the MIPS asm fallback src/asm/asm_func_0014AE90.cpp (decomp tree untouched;
 * tools/gamelink.py prefers this file for the address). Defines the same symbol, func_0014AE90.
 *
 * Behaviour: look the key up in its chain (_Get); when found: n->val = n->key = _null_ (key assigned first, then
 * val copied from the now-null key, refcounts released in that order), _usednodes--, Rehash(false) (0x0014B130,
 * may shrink the table). Missing key: no effect.
 *
 * Verification: ports/dreamcast/tests/asm_c (host differential test vs the tools/mips2c.py translation; see
 * SQTable_NewSlot_0014B7D0.cpp). Deviations: none intended. */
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

extern "C" void func_0014AE90(SQTable *t, const SQObject *key) {
    dc_trace[dc_trace_i++ & 31] = 0x0014AE90u;
    u32 ktype = key->type;
    u32 h = sq_hash(ktype, key->val) & (u32)(t->numofnodes - 1);
    u32 kval = key->val;
    SQHashNode *n = &P<SQHashNode>(t->nodes)[h];
    do {
        if (n->key.val == kval && n->key.type == ktype) break;
        n = P<SQHashNode>(n->next);
    } while (n);
    if (!n) return;
    sq_assign(&n->key, &D_00872DC0);
    sq_assign(&n->val, &n->key);
    t->usednodes--;
    func_0014B130(t, 0);
}
