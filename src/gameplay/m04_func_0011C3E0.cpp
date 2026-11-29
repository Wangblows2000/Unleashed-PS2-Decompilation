#include "common.h"
/* Looks like Squirrel sq_weakref (TENTATIVE): push weak ref of a refcounted stack object, else the object. */
class RCB11C3E0 { public: virtual void v0(); virtual void Release(); };
class RC11C3E0 : public RCB11C3E0 { public: u32 ref; };
union Val11C3E0 { RC11C3E0* p; f32 f; };
struct Obj11C3E0 { u32 type; Val11C3E0 val; };
struct ObjPtr11C3E0 : public Obj11C3E0 {
    ObjPtr11C3E0(const Obj11C3E0& o) { type = o.type; val = o.val; if (type & 0x08000000) val.p->ref++; }
    ObjPtr11C3E0(RC11C3E0* w) { type = 0x08010000; val.p = w; if (type & 0x08000000) val.p->ref++; }
    ~ObjPtr11C3E0() { if ((type & 0x08000000) && --val.p->ref == 0) val.p->Release(); }
};
struct VM11C3E0 { char pad[0x34]; s32 stackbase; };
extern "C" Obj11C3E0* func_00157790(VM11C3E0* v, s32 n);
extern "C" Obj11C3E0* func_00157770(VM11C3E0* v, s32 n);
extern "C" RC11C3E0* func_0013ED00(RC11C3E0* p, u32 type);
extern "C" void func_001576B0(VM11C3E0* v, const ObjPtr11C3E0& o);
inline Obj11C3E0* stack_get11C3E0(VM11C3E0* v, s32 idx) {
    if (idx >= 0) return func_00157790(v, idx + v->stackbase - 1);
    return func_00157770(v, idx);
}
extern "C" void func_0011C3E0(VM11C3E0* v, s32 idx) {
    Obj11C3E0* o = stack_get11C3E0(v, idx);
    if (o->type & 0x08000000) {
        func_001576B0(v, ObjPtr11C3E0(func_0013ED00(o->val.p, o->type)));
        return;
    }
    func_001576B0(v, ObjPtr11C3E0(*o));
}
