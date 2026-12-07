/* SQVM::FallBackGet(const SQObjectPtr &self, const SQObjectPtr &key, SQObjectPtr &dest, bool raw)
 * -- original 0x00155A60 (Squirrel 2.x sqvm.cpp; SQClass::Get and the string indexer inlined)
 *
 * Readable C replacement for the MIPS asm fallback src/asm/asm_s12r_func_00155A60.cpp (decomp tree untouched;
 * tools/gamelink.py prefers this file for the address). Defines the same symbol, func_00155A60.
 *
 * Behaviour by type(self) (return 1 = found, dest written; 0 = not found):
 *   OT_CLASS     class->_members->Get(key,dest) (SQTable::Get 0x0014B650); member index = low 24 bits of dest:
 *                field (bit 0x02000000): dest = realval(class->_defaultvalues[idx]) (weakref -> its _obj, assign
 *                0x0011A890); method: dest = class->_methods[idx] (assign 0x00118C60). Element address 0x0011A920.
 *   OT_TABLE / OT_USERDATA  delegate (+0x18): Get(SQObjectPtr(delegate), key, dest, raw, false) (SQVM::Get
 *                0x00155790; only the low byte of its result is tested); raw -> 0; Push(self), Push(key),
 *                CallMetaMethod(delegable, MT_GET=7, 2, dest) (0x001572A0). Then OT_TABLE (non-raw):
 *                _table_ddel->Get, else 0.
 *   OT_ARRAY / numbers / OT_GENERATOR / OT_CLOSURE+OT_NATIVECLOSURE / OT_THREAD / OT_WEAKREF:
 *                raw -> 0, else the shared-state default delegate table ->Get(key, dest).
 *   OT_STRING    numeric key (type bit 0x04000000; float keys truncated): n; if abs(n) (0x0067B578) < _len:
 *                n < 0 -> n = _len - n (original Squirrel 2.1 behaviour, kept); dest = SQInteger((s8)str[n])
 *                (old dest released before the store, as SQObjectPtr::operator=(SQInteger)); else 0.
 *                Non-numeric: raw -> 0, else _string_ddel->Get.
 *   OT_INSTANCE  raw -> 0; Push(self), Push(key); CallMetaMethod(...) ? 1 : _instance_ddel->Get(key, dest).
 * Default delegates (SQSharedState, v+0x80): +0x4C table, +0x54 array, +0x5C string, +0x64 number,
 * +0x6C generator, +0x74 closure, +0x7C thread, +0x8C instance, +0x94 weakref.
 *
 * Verification: ports/dreamcast/tests/asm_c (host differential test vs the tools/mips2c.py translation: every
 * self type incl. unknown ones, raw 0/1/0x100, scripted callee results incl. values with zero low byte, string
 * indexing incl. negative/out-of-range/float keys; callee logs, return value, memory image, dc_trace).
 * Deviations: none intended. Results returned straight from SQTable::Get are passed through unmodified. */
#include "common.h"

typedef unsigned long dc_uptr;   /* host-neutral pointer<->u32 (32-bit on SH-4) */
enum {
    OT_INTEGER = 0x05000002, OT_FLOAT = 0x05000004, OT_BOOL = 0x01000008, OT_STRING = 0x08000010,
    OT_TABLE = 0x0A000020, OT_ARRAY = 0x08000040, OT_USERDATA = 0x0A000080, OT_CLOSURE = 0x08000100,
    OT_NATIVECLOSURE = 0x08000200, OT_GENERATOR = 0x08000400, OT_THREAD = 0x08001000, OT_CLASS = 0x08004000,
    OT_INSTANCE = 0x0A008000, OT_WEAKREF = 0x08010000,
    SQOBJECT_REF_COUNTED = 0x08000000, SQOBJECT_NUMERIC = 0x04000000, MEMBER_TYPE_FIELD = 0x02000000, MT_GET = 7
};
struct SQObject { u32 type; u32 val; };
struct SQVM { u8 pad[0x80]; u32 ss; };
template <class T> static inline T *P(u32 a) { return (T *)(dc_uptr)a; }

typedef u32 (*MIPS_FN_I)(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void *mips_resolve(u32 addr);
extern "C" volatile u32 dc_trace[32];
extern "C" volatile u32 dc_trace_i;
extern "C" u32 func_0014B650(u32 table, const SQObject *key, SQObject *dest);            /* SQTable::Get */
extern "C" u32 func_0011A920(u32 vec, u32 idx);                                         /* &sqvector<T>[idx] */
extern "C" void func_0011A890(SQObject *dest, u32 src);                                 /* SQObjectPtr = */
extern "C" void func_00118C60(SQObject *dest, u32 src);                                 /* SQObjectPtr = */
extern "C" u32 func_00155790(SQVM *v, const SQObject *self, const SQObject *key, SQObject *dest, u32 raw, u32 fetchroot);   /* SQVM::Get */
extern "C" u32 func_001572A0(SQVM *v, u32 delegable, u32 mt, u32 nargs, SQObject *outres);   /* SQVM::CallMetaMethod */
extern "C" s32 func_0067B578(s32 x);                                                     /* abs */
extern "C" void SQVM_Push(SQVM *v, const SQObject *o);

static inline void sq_release(u32 obj) {
    u32 *o = P<u32>(obj);
    if (--o[1] == 0) ((MIPS_FN_I)mips_resolve(P<u32>(o[0])[3]))(obj, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
/* _xxx_ddel->Get(key, dest): default delegate table at shared state + off */
static inline u32 ddel_get(SQVM *v, u32 off, const SQObject *key, SQObject *dest) {
    return func_0014B650(P<u32>(v->ss)[off / 4], key, dest);
}

extern "C" u32 func_00155A60(SQVM *v, const SQObject *self, const SQObject *key, SQObject *dest, u32 raw) {
    dc_trace[dc_trace_i++ & 31] = 0x00155A60u;
    switch (self->type) {
    case OT_WEAKREF: return raw ? 0 : ddel_get(v, 0x94, key, dest);
    case OT_THREAD: return raw ? 0 : ddel_get(v, 0x7C, key, dest);
    case OT_NATIVECLOSURE:
    case OT_CLOSURE: return raw ? 0 : ddel_get(v, 0x74, key, dest);
    case OT_GENERATOR: return raw ? 0 : ddel_get(v, 0x6C, key, dest);
    case OT_BOOL:
    case OT_FLOAT:
    case OT_INTEGER: return raw ? 0 : ddel_get(v, 0x64, key, dest);
    case OT_ARRAY: return raw ? 0 : ddel_get(v, 0x54, key, dest);

    case OT_INSTANCE:
        if (raw) return 0;
        SQVM_Push(v, self);
        SQVM_Push(v, key);
        if (func_001572A0(v, self->val, MT_GET, 2, dest)) return 1;
        return ddel_get(v, 0x8C, key, dest);

    case OT_STRING: {
        if (!(key->type & SQOBJECT_NUMERIC)) return raw ? 0 : ddel_get(v, 0x5C, key, dest);
        s32 n;
        if (key->type != OT_FLOAT) n = (s32)key->val;
        else { union { u32 u; f32 f; } c; c.u = key->val; n = (s32)c.f; }   /* cvt.w.s (truncate) */
        u32 str = self->val;
        s32 len = P<s32>(str)[0x14 / 4];                 /* SQString::_len */
        if (!(func_0067B578(n) < len)) return 0;
        if (n < 0) n = len - n;
        s32 ch = *P<s8>(str + 0x1C + (u32)n);              /* SQString::_val[n] */
        if (dest->type & SQOBJECT_REF_COUNTED) sq_release(dest->val);   /* operator=(SQInteger) */
        dest->val = (u32)ch;
        dest->type = OT_INTEGER;
        return 1;
    }

    case OT_TABLE:
    case OT_USERDATA: {
        u32 delegate = P<u32>(self->val)[0x18 / 4];        /* SQDelegable::_delegate */
        if (delegate) {
            SQObject tmp;                                 /* SQObjectPtr(SQTable*) */
            tmp.val = delegate;
            tmp.type = OT_TABLE;
            P<u32>(delegate)[1]++;
            u8 found = (u8)func_00155790(v, &tmp, key, dest, raw, 0);
            if (tmp.type & SQOBJECT_REF_COUNTED) sq_release(tmp.val);
            if (found) return 1;
            if (raw) return 0;
            SQVM_Push(v, self);
            SQVM_Push(v, key);
            if (func_001572A0(v, self->val, MT_GET, 2, dest)) return 1;
        }
        if (self->type != OT_TABLE) return 0;
        return raw ? 0 : ddel_get(v, 0x4C, key, dest);
    }

    case OT_CLASS: {
        u32 cls = self->val;
        if (!func_0014B650(P<u32>(cls)[0x18 / 4], key, dest)) return 0;   /* _members->Get */
        u32 mv = dest->val;
        u32 idx = mv & 0x00FFFFFF;                        /* _member_idx */
        if (mv & MEMBER_TYPE_FIELD) {
            u32 o = func_0011A920(cls + 0x20, idx);       /* _defaultvalues[idx].val */
            if (P<SQObject>(o)->type == OT_WEAKREF) o = P<SQObject>(o)->val + 0xC;   /* _realval: weakref->_obj */
            func_0011A890(dest, o);
        } else {
            func_00118C60(dest, func_0011A920(cls + 0x2C, idx));   /* _methods[idx].val */
        }
        return 1;
    }
    default: return 0;
    }
}
