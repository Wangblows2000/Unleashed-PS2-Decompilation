// Family template: registers 15 named entries on the member at +@N0@ (generalises w15_reg_states7 to 15
// entries; ids and factories come from the table below, read from each member's lui/lw and jal fields and
// verified by the relocation compare): virtual call (slot 2) on it with `this`, then 15 x
// func_00161CB0(member, CO(name id), factory()) with a CO_<ctor>_<dtor> temporary built from a u32 id and a
// 32-byte boost::function0-like object returned by value (destroyed inline: manager op 1, vtable = 0);
// finally func_00163B50(member). Interpretation (TENTATIVE): state registration by name. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS15_TABLE
#define DEF_W15RS15_TABLE
#define W15RS15_CAT2(a, b) a##b
#define W15RS15_CAT(a, b) W15RS15_CAT2(a, b)
#define W15RS15_ID0_00907450 D_0093FA28
#define W15RS15_F0_00907450 func_0090BAF0
#define W15RS15_ID1_00907450 D_0093FA38
#define W15RS15_F1_00907450 func_0090BC70
#define W15RS15_ID2_00907450 D_0093FA58
#define W15RS15_F2_00907450 func_0090BDF0
#define W15RS15_ID3_00907450 D_0093FA48
#define W15RS15_F3_00907450 func_0090BF80
#define W15RS15_ID4_00907450 D_0093FA68
#define W15RS15_F4_00907450 func_0090C120
#define W15RS15_ID5_00907450 D_0093FA78
#define W15RS15_F5_00907450 func_0090C2D0
#define W15RS15_ID6_00907450 D_0093FA88
#define W15RS15_F6_00907450 func_0090C470
#define W15RS15_ID7_00907450 D_0093FA98
#define W15RS15_F7_00907450 func_0090C610
#define W15RS15_ID8_00907450 D_0093FAA8
#define W15RS15_F8_00907450 func_0090C790
#define W15RS15_ID9_00907450 D_0093FAB8
#define W15RS15_F9_00907450 func_0090C920
#define W15RS15_ID10_00907450 D_0093FAD0
#define W15RS15_F10_00907450 func_0090CAA0
#define W15RS15_ID11_00907450 D_0093FAE0
#define W15RS15_F11_00907450 func_0090CC20
#define W15RS15_ID12_00907450 D_0093FB20
#define W15RS15_F12_00907450 func_0090CDA0
#define W15RS15_ID13_00907450 D_0093FB30
#define W15RS15_F13_00907450 func_0090CF20
#define W15RS15_ID14_00907450 D_0093FB48
#define W15RS15_F14_00907450 func_0090D0B0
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
extern u32 W15RS15_CAT(W15RS15_ID0_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F0_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID1_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F1_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID2_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F2_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID3_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F3_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID4_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F4_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID5_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F5_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID6_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F6_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID7_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F7_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID8_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F8_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID9_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F9_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID10_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F10_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID11_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F11_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID12_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F12_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID13_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F13_, @SELF@)();
extern u32 W15RS15_CAT(W15RS15_ID14_, @SELF@)[]; W15RsFunction W15RS15_CAT(W15RS15_F14_, @SELF@)();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID0_, @SELF@)[0]), W15RS15_CAT(W15RS15_F0_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID1_, @SELF@)[0]), W15RS15_CAT(W15RS15_F1_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID2_, @SELF@)[0]), W15RS15_CAT(W15RS15_F2_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID3_, @SELF@)[0]), W15RS15_CAT(W15RS15_F3_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID4_, @SELF@)[0]), W15RS15_CAT(W15RS15_F4_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID5_, @SELF@)[0]), W15RS15_CAT(W15RS15_F5_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID6_, @SELF@)[0]), W15RS15_CAT(W15RS15_F6_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID7_, @SELF@)[0]), W15RS15_CAT(W15RS15_F7_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID8_, @SELF@)[0]), W15RS15_CAT(W15RS15_F8_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID9_, @SELF@)[0]), W15RS15_CAT(W15RS15_F9_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID10_, @SELF@)[0]), W15RS15_CAT(W15RS15_F10_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID11_, @SELF@)[0]), W15RS15_CAT(W15RS15_F11_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID12_, @SELF@)[0]), W15RS15_CAT(W15RS15_F12_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID13_, @SELF@)[0]), W15RS15_CAT(W15RS15_F13_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15_CAT(W15RS15_ID14_, @SELF@)[0]), W15RS15_CAT(W15RS15_F14_, @SELF@)());
    func_00163B50(&self->sm);
}
