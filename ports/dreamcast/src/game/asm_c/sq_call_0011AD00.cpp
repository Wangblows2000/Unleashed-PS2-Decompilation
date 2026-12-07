/* sq_call(HSQUIRRELVM v, SQInteger params, SQBool retval, SQBool raiseerror) -- original 0x0011AD00
 * (Squirrel 2.x sqapi.cpp; the game's build returns -1 on failure without sq_throwerror)
 *
 * Readable C replacement for the MIPS asm fallback src/asm/sq_call_0011AD00.cpp (decomp tree untouched;
 * tools/gamelink.py prefers this file for the address). Defines the same symbol, sq_call (config/symbols.txt).
 *
 * Behaviour: SQObjectPtr res (null); ok = v->Call(v->GetUp(-(params+1)), params, v->_top - params, res,
 * raiseerror != 0) (SQVM::Call 0x00157010, GetUp 0x00157770); v->Pop(params) (0x001575E0) in both outcomes.
 * Success: if retval, v->Push(res) (0x001576B0); returns 0. Failure: returns -1. res is released on every path.
 * All flag tests are full-register (!= 0), as in the original.
 *
 * Verification: ports/dreamcast/tests/asm_c (host differential test vs the tools/mips2c.py translation: random
 * params/retval/raiseerror incl. non-0/1 flag values, Call success/failure, refcounted results; callee logs incl.
 * the pushed object, return value, memory image, dc_trace). Deviations: none intended. */
#include "common.h"

typedef unsigned long dc_uptr;   /* host-neutral pointer<->u32 (32-bit on SH-4) */
enum { OT_NULL = 0x01000001, SQOBJECT_REF_COUNTED = 0x08000000 };
struct SQObject { u32 type; u32 val; };
struct SQVM { u8 pad[0x30]; s32 top; };
template <class T> static inline T *P(u32 a) { return (T *)(dc_uptr)a; }

typedef u32 (*MIPS_FN_I)(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void *mips_resolve(u32 addr);
extern "C" volatile u32 dc_trace[32];
extern "C" volatile u32 dc_trace_i;
extern "C" u32 func_00157770(SQVM *v, s32 n);                    /* SQVM::GetUp(n) -> SQObjectPtr* */
extern "C" u32 func_00157010(SQVM *v, u32 closure, s32 nparams, s32 stackbase, SQObject *outres, u32 raiseerror);   /* SQVM::Call */
extern "C" void func_001575E0(SQVM *v, s32 n);                   /* SQVM::Pop(n) */
extern "C" void SQVM_Push(SQVM *v, const SQObject *o);           /* SQVM::Push (0x001576B0) */

static inline void sq_release(u32 obj) {
    u32 *o = P<u32>(obj);
    if (--o[1] == 0) ((MIPS_FN_I)mips_resolve(P<u32>(o[0])[3]))(obj, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

extern "C" s32 sq_call(SQVM *v, s32 params, u32 retval, u32 raiseerror) {
    dc_trace[dc_trace_i++ & 31] = 0x0011AD00u;
    SQObject res;
    res.type = OT_NULL;
    res.val = 0;
    u32 closure = func_00157770(v, -(params + 1));
    u32 ok = func_00157010(v, closure, params, v->top - params, &res, raiseerror != 0);
    s32 ret;
    if (ok != 0) {
        func_001575E0(v, params);
        if (retval != 0) SQVM_Push(v, &res);
        ret = 0;
    } else {
        func_001575E0(v, params);
        ret = -1;
    }
    if (res.type & SQOBJECT_REF_COUNTED) sq_release(res.val);
    return ret;
}
