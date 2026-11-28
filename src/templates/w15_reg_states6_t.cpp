// Family template: registers 6 named entries on the member at +@N0@ (generalises w15_reg_states7 to 6
// entries; ids and factories come from the table below, read from each member's lui/lw and jal fields and
// verified by the relocation compare): virtual call (slot 2) on it with `this`, then 6 x
// func_00161CB0(member, CO(name id), factory()) with a CO_<ctor>_<dtor> temporary built from a u32 id and a
// 32-byte boost::function0-like object returned by value (destroyed inline: manager op 1, vtable = 0);
// finally func_00163B50(member). Interpretation (TENTATIVE): state registration by name. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS6_TABLE
#define DEF_W15RS6_TABLE
#define W15RS6_CAT2(a, b) a##b
#define W15RS6_CAT(a, b) W15RS6_CAT2(a, b)
#define W15RS6_ID0_0092C140 D_00945488
#define W15RS6_F0_0092C140 func_0092F400
#define W15RS6_ID1_0092C140 D_00945498
#define W15RS6_F1_0092C140 func_0092F580
#define W15RS6_ID2_0092C140 D_009454A8
#define W15RS6_F2_0092C140 func_0092F700
#define W15RS6_ID3_0092C140 D_009454B8
#define W15RS6_F3_0092C140 func_0092F880
#define W15RS6_ID4_0092C140 D_009454C8
#define W15RS6_F4_0092C140 func_0092FA00
#define W15RS6_ID5_0092C140 D_009454D8
#define W15RS6_F5_0092C140 func_0092FB80
#endif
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
extern u32 W15RS6_CAT(W15RS6_ID0_, @SELF@)[]; W15RsFunction W15RS6_CAT(W15RS6_F0_, @SELF@)();
extern u32 W15RS6_CAT(W15RS6_ID1_, @SELF@)[]; W15RsFunction W15RS6_CAT(W15RS6_F1_, @SELF@)();
extern u32 W15RS6_CAT(W15RS6_ID2_, @SELF@)[]; W15RsFunction W15RS6_CAT(W15RS6_F2_, @SELF@)();
extern u32 W15RS6_CAT(W15RS6_ID3_, @SELF@)[]; W15RsFunction W15RS6_CAT(W15RS6_F3_, @SELF@)();
extern u32 W15RS6_CAT(W15RS6_ID4_, @SELF@)[]; W15RsFunction W15RS6_CAT(W15RS6_F4_, @SELF@)();
extern u32 W15RS6_CAT(W15RS6_ID5_, @SELF@)[]; W15RsFunction W15RS6_CAT(W15RS6_F5_, @SELF@)();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS6_CAT(W15RS6_ID0_, @SELF@)[0]), W15RS6_CAT(W15RS6_F0_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS6_CAT(W15RS6_ID1_, @SELF@)[0]), W15RS6_CAT(W15RS6_F1_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS6_CAT(W15RS6_ID2_, @SELF@)[0]), W15RS6_CAT(W15RS6_F2_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS6_CAT(W15RS6_ID3_, @SELF@)[0]), W15RS6_CAT(W15RS6_F3_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS6_CAT(W15RS6_ID4_, @SELF@)[0]), W15RS6_CAT(W15RS6_F4_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS6_CAT(W15RS6_ID5_, @SELF@)[0]), W15RS6_CAT(W15RS6_F5_, @SELF@)());
    func_00163B50(&self->sm);
}
