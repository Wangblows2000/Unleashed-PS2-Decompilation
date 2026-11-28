// Family template: registers 7 named entries on the member at +@N0@: first a virtual call (slot 2) on it with
// `this`, then 7 x func_00161CB0(member, CO(name id), factory()) where CO_<ctor>_<dtor> is a temporary
// (ctor from a u32 id read from data, dtor with -1) and factory() returns a boost::function0-like object by value
// (32-byte object; destroyed inline: manager op 1 = destroy, then vtable = 0); finally func_00163B50(member).
// Interpretation (TENTATIVE): state-machine/state registration by name. Names UNKNOWN.
// @A0@/@A1@ CO ctor/dtor, @A2@..@A8@ name ids, @A9@..@A15@ factories.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS_@A0@_@A1@
#define DEF_W15RS_@A0@_@A1@
struct CO_@A0@_@A1@ { u32 unk0, unk4, unk8; CO_@A0@_@A1@(u32 a); ~CO_@A0@_@A1@(); };
#endif
#ifndef DEF_W15RS_COMMON
#define DEF_W15RS_COMMON
union W15RsAny { void* obj_ptr; void (*func_ptr)(); };
typedef void (*W15RsManager)(W15RsAny& in, W15RsAny& out, s32 op);
struct W15RsVtable { W15RsManager manager; void* invoker; };
struct W15RsFunction {
    W15RsVtable* vtable;
    W15RsAny functor;
    u8 unk8[0x18];
    ~W15RsFunction() {
        if (vtable) {
            if (vtable->manager) vtable->manager(functor, functor, 1);
            vtable = 0;
        }
    }
};
struct W15RsMachine {
    virtual void v0();
    virtual void v1();
    virtual void begin(void* owner);
};
extern "C" void func_00163B50(W15RsMachine* m);
#endif
extern "C" {
extern u32 D_@A2@[]; extern u32 D_@A3@[]; extern u32 D_@A4@[]; extern u32 D_@A5@[]; extern u32 D_@A6@[]; extern u32 D_@A7@[];
extern u32 D_@A8@[];
W15RsFunction func_@A9@(); W15RsFunction func_@A10@(); W15RsFunction func_@A11@(); W15RsFunction func_@A12@();
W15RsFunction func_@A13@(); W15RsFunction func_@A14@(); W15RsFunction func_@A15@();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(D_@A2@[0]), func_@A9@());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(D_@A3@[0]), func_@A10@());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(D_@A4@[0]), func_@A11@());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(D_@A5@[0]), func_@A12@());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(D_@A6@[0]), func_@A13@());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(D_@A7@[0]), func_@A14@());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(D_@A8@[0]), func_@A15@());
    func_00163B50(&self->sm);
}
