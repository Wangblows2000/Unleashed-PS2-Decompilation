/* sq_newclosure(HSQUIRRELVM v, SQFUNCTION func, SQUnsignedInteger nfreevars) -- original 0x00117E60
 * (Squirrel 2.x sqapi.cpp; SQNativeClosure::Create and its constructor inlined)
 *
 * Readable C replacement for the MIPS asm fallback src/asm/asm_func_00117E60.cpp (decomp tree untouched;
 * tools/gamelink.py prefers this file for the address). Defines the same symbol, func_00117E60.
 *
 * Behaviour: allocate a 0x48-byte SQNativeClosure (0x0013EAD0), construct it (vptr stores of the base-class chain
 * 0x0084B1E0 -> 0x0084B0A0 -> 0x0084B130, refcount/weakref 0, empty _outervalues/_typecheck vectors, _env and
 * _name null, _function = func, _sharedstate = v->_sharedstate) and link it into ss->_gc_chain (0x00149E70, ss+0x3C).
 * Then nfreevars times: _outervalues.push_back(v->Top()) (vector growth through the realloc 0x0013EAE0: capacity
 * doubles, minimum 4) and v->Pop(). Finally v->Push(SQObjectPtr(closure)) with the temporary's addref/release.
 *
 * SQNativeClosure layout used: +0 vptr, +4 _uiRef, +8 _weakref, +0xC/+0x10 _next/_prev, +0x14 _sharedstate,
 * +0x18 _uiMark?, +0x1C..+0x24 _typecheck vector, +0x28 _outervalues._vals, +0x2C _size, +0x30 _allocated,
 * +0x34/+0x38 _env (SQObjectPtr), +0x3C _function, +0x40/+0x44 _name (SQObjectPtr).
 *
 * Verification: ports/dreamcast/tests/asm_c (host differential test vs the tools/mips2c.py translation: memory
 * image, callee call logs incl. pushed object contents, dc_trace entries; random nfreevars 0..12 and stack
 * contents incl. refcounted objects, vector growth). Deviations: none intended. The original's null-allocation
 * path (delay-slot store to address 0x18) is reproduced as the same faulting store. */
#include "common.h"

typedef unsigned long dc_uptr;   /* host-neutral pointer<->u32 (32-bit on SH-4) */
enum { OT_NULL = 0x01000001, OT_NATIVECLOSURE = 0x08000200, SQOBJECT_REF_COUNTED = 0x08000000 };
struct SQObject { u32 type; u32 val; };
struct SQVM { u8 pad[0x80]; u32 sharedstate; };
struct SQNativeClosure {
    u32 vptr, uiRef, weakref, next, prev, sharedstate, mark;   /* +0x00 .. +0x18 */
    u32 typecheck[3];                                          /* +0x1C .. +0x24 */
    u32 outer_vals, outer_size, outer_alloc;                   /* +0x28 .. +0x30 */
    SQObject env;                                              /* +0x34 */
    u32 function;                                              /* +0x3C */
    SQObject name;                                             /* +0x40 */
};
template <class T> static inline T *P(u32 a) { return (T *)(dc_uptr)a; }
static inline u32 A(const void *p) { return (u32)(dc_uptr)p; }

typedef u32 (*MIPS_FN_I)(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void *mips_resolve(u32 addr);
extern "C" volatile u32 dc_trace[32];
extern "C" volatile u32 dc_trace_i;
extern "C" u32 func_0013EAD0(u32 size);                           /* SQ_MALLOC */
extern "C" u32 func_0013EAE0(u32 p, u32 oldsize, u32 newsize);    /* SQ_REALLOC */
extern "C" void func_00149E70(u32 chain, u32 obj);                 /* ADD_TO_CHAIN */
extern "C" u32 func_00157750(SQVM *v);                            /* SQVM::Top() -> SQObjectPtr* */
extern "C" void func_00157540(SQVM *v);                           /* SQVM::Pop() */
extern "C" void SQVM_Push(SQVM *v, const SQObject *o);            /* SQVM::Push (0x001576B0) */

static inline void sq_release(u32 obj) {
    u32 *o = P<u32>(obj);
    if (--o[1] == 0) ((MIPS_FN_I)mips_resolve(P<u32>(o[0])[3]))(obj, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

extern "C" void func_00117E60(SQVM *v, u32 func, u32 nfreevars) {
    dc_trace[dc_trace_i++ & 31] = 0x00117E60u;
    u32 ss = v->sharedstate;
    u32 nca = func_0013EAD0(sizeof(SQNativeClosure));
    SQNativeClosure *nc = P<SQNativeClosure>(nca);
    if (nca == 0) {
        *(volatile u32 *)(dc_uptr)0x18 = 0;   /* original: placement-new null check, delay-slot store */
    } else {
        nc->vptr = 0x0084B1E0; nc->uiRef = 0; nc->weakref = 0;   /* SQRefCounted */
        nc->vptr = 0x0084B0A0;                                    /* SQCollectable */
        nc->vptr = 0x0084B130;                                    /* SQNativeClosure */
        nc->typecheck[0] = nc->typecheck[1] = nc->typecheck[2] = 0;
        nc->outer_vals = nc->outer_size = nc->outer_alloc = 0;
        nc->env.type = OT_NULL; nc->env.val = 0;
        nc->name.type = OT_NULL; nc->name.val = 0;
        nc->function = func;
        nc->next = 0; nc->prev = 0;
        nc->sharedstate = ss;
        func_00149E70(ss + 0x3C, nca);
        nc->mark = 0;
    }
    for (u32 i = 0; i < nfreevars; i++) {
        const SQObject *top = P<SQObject>(func_00157750(v));
        if (nc->outer_size >= nc->outer_alloc) {   /* sqvector::push_back -> _realloc */
            u32 newcap = nc->outer_size * 2;
            if (newcap == 0) newcap = 4;
            nc->outer_vals = func_0013EAE0(nc->outer_vals, nc->outer_alloc * sizeof(SQObject), newcap * sizeof(SQObject));
            nc->outer_alloc = newcap;
        }
        u32 idx = nc->outer_size++;
        u32 slot_a = nc->outer_vals + idx * sizeof(SQObject);
        if (slot_a != 0) {                         /* placement new SQObjectPtr(top) */
            SQObject *slot = P<SQObject>(slot_a);
            slot->type = top->type;
            slot->val = top->val;
            if (slot->type & SQOBJECT_REF_COUNTED) P<u32>(slot->val)[1]++;
        }
        func_00157540(v);
    }
    SQObject tmp;                                  /* SQObjectPtr(nc) */
    tmp.val = nca;
    tmp.type = OT_NATIVECLOSURE;
    nc->uiRef++;
    SQVM_Push(v, &tmp);
    if (tmp.type & SQOBJECT_REF_COUNTED) sq_release(tmp.val);
}
