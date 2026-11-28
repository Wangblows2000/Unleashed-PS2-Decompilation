// Family template: registers 16 named entries on the member at +@N0@ (generalises w15_reg_states7 to 16
// entries; ids and factories come from the table below, read from each member's lui/lw and jal fields and
// verified by the relocation compare): virtual call (slot 2) on it with `this`, then 16 x
// func_00161CB0(member, CO(name string), factory()) with a CO_<ctor>_<dtor> temporary built from a string and a
// 32-byte boost::function0-like object returned by value (destroyed inline: manager op 1, vtable = 0);
// finally func_00163B50(member). Interpretation (TENTATIVE): state registration by name. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS16P_TABLE
#define DEF_W15RS16P_TABLE
#define W15RS16P_CAT2(a, b) a##b
#define W15RS16P_CAT(a, b) W15RS16P_CAT2(a, b)
#define W15RS16P_ID0_0037CF70 D_007ECE28
#define W15RS16P_F0_0037CF70 func_00381130
#define W15RS16P_ID1_0037CF70 D_007ECE30
#define W15RS16P_F1_0037CF70 func_00381410
#define W15RS16P_ID2_0037CF70 D_007ECE38
#define W15RS16P_F2_0037CF70 func_003816C0
#define W15RS16P_ID3_0037CF70 D_007ECE40
#define W15RS16P_F3_0037CF70 func_003818B0
#define W15RS16P_ID4_0037CF70 D_007ECE48
#define W15RS16P_F4_0037CF70 func_00381AA0
#define W15RS16P_ID5_0037CF70 D_007ECE50
#define W15RS16P_F5_0037CF70 func_00381CD0
#define W15RS16P_ID6_0037CF70 D_007ECE58
#define W15RS16P_F6_0037CF70 func_00381EC0
#define W15RS16P_ID7_0037CF70 D_007ECE60
#define W15RS16P_F7_0037CF70 func_003820F0
#define W15RS16P_ID8_0037CF70 D_007ECE68
#define W15RS16P_F8_0037CF70 func_003822E0
#define W15RS16P_ID9_0037CF70 D_007ECE70
#define W15RS16P_F9_0037CF70 func_00382540
#define W15RS16P_ID10_0037CF70 D_007ECE78
#define W15RS16P_F10_0037CF70 func_00382730
#define W15RS16P_ID11_0037CF70 D_007ECE80
#define W15RS16P_F11_0037CF70 func_00382920
#define W15RS16P_ID12_0037CF70 D_007ECE90
#define W15RS16P_F12_0037CF70 func_00382B10
#define W15RS16P_ID13_0037CF70 D_007ECE98
#define W15RS16P_F13_0037CF70 func_00382D00
#define W15RS16P_ID14_0037CF70 D_007ECEA8
#define W15RS16P_F14_0037CF70 func_00382EF0
#define W15RS16P_ID15_0037CF70 D_007ECEB0
#define W15RS16P_F15_0037CF70 func_003830E0
#endif
#ifndef DEF_W15RS_@A0@_@A1@
#define DEF_W15RS_@A0@_@A1@
struct CO_@A0@_@A1@ { u32 unk0, unk4, unk8; CO_@A0@_@A1@(const char* a); ~CO_@A0@_@A1@(); };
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
extern char W15RS16P_CAT(W15RS16P_ID0_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F0_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID1_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F1_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID2_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F2_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID3_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F3_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID4_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F4_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID5_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F5_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID6_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F6_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID7_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F7_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID8_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F8_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID9_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F9_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID10_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F10_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID11_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F11_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID12_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F12_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID13_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F13_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID14_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F14_, @SELF@)();
extern char W15RS16P_CAT(W15RS16P_ID15_, @SELF@)[]; W15RsFunction W15RS16P_CAT(W15RS16P_F15_, @SELF@)();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID0_, @SELF@)), W15RS16P_CAT(W15RS16P_F0_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID1_, @SELF@)), W15RS16P_CAT(W15RS16P_F1_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID2_, @SELF@)), W15RS16P_CAT(W15RS16P_F2_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID3_, @SELF@)), W15RS16P_CAT(W15RS16P_F3_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID4_, @SELF@)), W15RS16P_CAT(W15RS16P_F4_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID5_, @SELF@)), W15RS16P_CAT(W15RS16P_F5_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID6_, @SELF@)), W15RS16P_CAT(W15RS16P_F6_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID7_, @SELF@)), W15RS16P_CAT(W15RS16P_F7_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID8_, @SELF@)), W15RS16P_CAT(W15RS16P_F8_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID9_, @SELF@)), W15RS16P_CAT(W15RS16P_F9_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID10_, @SELF@)), W15RS16P_CAT(W15RS16P_F10_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID11_, @SELF@)), W15RS16P_CAT(W15RS16P_F11_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID12_, @SELF@)), W15RS16P_CAT(W15RS16P_F12_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID13_, @SELF@)), W15RS16P_CAT(W15RS16P_F13_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID14_, @SELF@)), W15RS16P_CAT(W15RS16P_F14_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS16P_CAT(W15RS16P_ID15_, @SELF@)), W15RS16P_CAT(W15RS16P_F15_, @SELF@)());
    func_00163B50(&self->sm);
}
