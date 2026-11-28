// Family template: registers 12 named entries on the member at +@N0@ (generalises w15_reg_states7 to 12
// entries; ids and factories come from the table below, read from each member's lui/lw and jal fields and
// verified by the relocation compare): virtual call (slot 2) on it with `this`, then 12 x
// func_00161CB0(member, CO(name id), factory()) with a CO_<ctor>_<dtor> temporary built from a u32 id and a
// 32-byte boost::function0-like object returned by value (destroyed inline: manager op 1, vtable = 0);
// finally func_00163B50(member). Interpretation (TENTATIVE): state registration by name. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS12_TABLE
#define DEF_W15RS12_TABLE
#define W15RS12_CAT2(a, b) a##b
#define W15RS12_CAT(a, b) W15RS12_CAT2(a, b)
#define W15RS12_ID0_00938AD0 D_0097DC28
#define W15RS12_F0_00938AD0 func_00939FC0
#define W15RS12_ID1_00938AD0 D_0097DC38
#define W15RS12_F1_00938AD0 func_0093A260
#define W15RS12_ID2_00938AD0 D_0097DC50
#define W15RS12_F2_00938AD0 func_0093A450
#define W15RS12_ID3_00938AD0 D_0097DC60
#define W15RS12_F3_00938AD0 func_0093A640
#define W15RS12_ID4_00938AD0 D_0097DC70
#define W15RS12_F4_00938AD0 func_0093A830
#define W15RS12_ID5_00938AD0 D_0097DC80
#define W15RS12_F5_00938AD0 func_0093AA20
#define W15RS12_ID6_00938AD0 D_0097DC98
#define W15RS12_F6_00938AD0 func_0093AC10
#define W15RS12_ID7_00938AD0 D_0097DCD0
#define W15RS12_F7_00938AD0 func_0093AE00
#define W15RS12_ID8_00938AD0 D_0097DCC0
#define W15RS12_F8_00938AD0 func_0093AF80
#define W15RS12_ID9_00938AD0 D_0097DCB0
#define W15RS12_F9_00938AD0 func_0093B100
#define W15RS12_ID10_00938AD0 D_0097DCE0
#define W15RS12_F10_00938AD0 func_0093B280
#define W15RS12_ID11_00938AD0 D_0097DCF8
#define W15RS12_F11_00938AD0 func_0093B470
#define W15RS12_ID0_0093C320 D_0097E3D8
#define W15RS12_F0_0093C320 func_00939FC0
#define W15RS12_ID1_0093C320 D_0097E3E8
#define W15RS12_F1_0093C320 func_0093A260
#define W15RS12_ID2_0093C320 D_0097E400
#define W15RS12_F2_0093C320 func_0093A450
#define W15RS12_ID3_0093C320 D_0097E410
#define W15RS12_F3_0093C320 func_0093A640
#define W15RS12_ID4_0093C320 D_0097E420
#define W15RS12_F4_0093C320 func_0093A830
#define W15RS12_ID5_0093C320 D_0097E430
#define W15RS12_F5_0093C320 func_0093AA20
#define W15RS12_ID6_0093C320 D_0097E448
#define W15RS12_F6_0093C320 func_0093AC10
#define W15RS12_ID7_0093C320 D_0097E480
#define W15RS12_F7_0093C320 func_0093D800
#define W15RS12_ID8_0093C320 D_0097E470
#define W15RS12_F8_0093C320 func_0093D980
#define W15RS12_ID9_0093C320 D_0097E460
#define W15RS12_F9_0093C320 func_0093DB00
#define W15RS12_ID10_0093C320 D_0097E490
#define W15RS12_F10_0093C320 func_0093B280
#define W15RS12_ID11_0093C320 D_0097E4A8
#define W15RS12_F11_0093C320 func_0093B470
#define W15RS12_ID0_009441D0 D_0097EF68
#define W15RS12_F0_009441D0 func_00939FC0
#define W15RS12_ID1_009441D0 D_0097EF78
#define W15RS12_F1_009441D0 func_0093A260
#define W15RS12_ID2_009441D0 D_0097EF90
#define W15RS12_F2_009441D0 func_0093A450
#define W15RS12_ID3_009441D0 D_0097EFA0
#define W15RS12_F3_009441D0 func_0093A640
#define W15RS12_ID4_009441D0 D_0097EFB0
#define W15RS12_F4_009441D0 func_0093A830
#define W15RS12_ID5_009441D0 D_0097EFC0
#define W15RS12_F5_009441D0 func_0093AA20
#define W15RS12_ID6_009441D0 D_0097EFD8
#define W15RS12_F6_009441D0 func_0093AC10
#define W15RS12_ID7_009441D0 D_0097F010
#define W15RS12_F7_009441D0 func_00947C40
#define W15RS12_ID8_009441D0 D_0097F000
#define W15RS12_F8_009441D0 func_00947DC0
#define W15RS12_ID9_009441D0 D_0097EFF0
#define W15RS12_F9_009441D0 func_00947F40
#define W15RS12_ID10_009441D0 D_0097F020
#define W15RS12_F10_009441D0 func_0093B280
#define W15RS12_ID11_009441D0 D_0097F038
#define W15RS12_F11_009441D0 func_0093B470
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
extern u32 W15RS12_CAT(W15RS12_ID0_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F0_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID1_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F1_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID2_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F2_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID3_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F3_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID4_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F4_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID5_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F5_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID6_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F6_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID7_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F7_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID8_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F8_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID9_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F9_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID10_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F10_, @SELF@)();
extern u32 W15RS12_CAT(W15RS12_ID11_, @SELF@)[]; W15RsFunction W15RS12_CAT(W15RS12_F11_, @SELF@)();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID0_, @SELF@)[0]), W15RS12_CAT(W15RS12_F0_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID1_, @SELF@)[0]), W15RS12_CAT(W15RS12_F1_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID2_, @SELF@)[0]), W15RS12_CAT(W15RS12_F2_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID3_, @SELF@)[0]), W15RS12_CAT(W15RS12_F3_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID4_, @SELF@)[0]), W15RS12_CAT(W15RS12_F4_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID5_, @SELF@)[0]), W15RS12_CAT(W15RS12_F5_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID6_, @SELF@)[0]), W15RS12_CAT(W15RS12_F6_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID7_, @SELF@)[0]), W15RS12_CAT(W15RS12_F7_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID8_, @SELF@)[0]), W15RS12_CAT(W15RS12_F8_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID9_, @SELF@)[0]), W15RS12_CAT(W15RS12_F9_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID10_, @SELF@)[0]), W15RS12_CAT(W15RS12_F10_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12_CAT(W15RS12_ID11_, @SELF@)[0]), W15RS12_CAT(W15RS12_F11_, @SELF@)());
    func_00163B50(&self->sm);
}
