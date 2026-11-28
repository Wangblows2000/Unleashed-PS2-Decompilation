// Family template: registers 11 named entries on the member at +@N0@ (generalises w15_reg_states7 to 11
// entries; ids and factories come from the table below, read from each member's lui/lw and jal fields and
// verified by the relocation compare): virtual call (slot 2) on it with `this`, then 11 x
// func_00161CB0(member, CO(name string), factory()) with a CO_<ctor>_<dtor> temporary built from a string and a
// 32-byte boost::function0-like object returned by value (destroyed inline: manager op 1, vtable = 0);
// finally func_00163B50(member). Interpretation (TENTATIVE): state registration by name. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS11P_TABLE
#define DEF_W15RS11P_TABLE
#define W15RS11P_CAT2(a, b) a##b
#define W15RS11P_CAT(a, b) W15RS11P_CAT2(a, b)
#define W15RS11P_ID0_009107C0 D_00978F58
#define W15RS11P_F0_009107C0 func_00915820
#define W15RS11P_ID1_009107C0 D_00978F88
#define W15RS11P_F1_009107C0 func_00915AC0
#define W15RS11P_ID2_009107C0 D_00978F90
#define W15RS11P_F2_009107C0 func_00915CB0
#define W15RS11P_ID3_009107C0 D_00978F98
#define W15RS11P_F3_009107C0 func_00915EA0
#define W15RS11P_ID4_009107C0 D_00978FA0
#define W15RS11P_F4_009107C0 func_00916090
#define W15RS11P_ID5_009107C0 D_00978FA8
#define W15RS11P_F5_009107C0 func_00916280
#define W15RS11P_ID6_009107C0 D_00978FB0
#define W15RS11P_F6_009107C0 func_00916470
#define W15RS11P_ID7_009107C0 D_00978FB8
#define W15RS11P_F7_009107C0 func_00916660
#define W15RS11P_ID8_009107C0 D_00978FC0
#define W15RS11P_F8_009107C0 func_00916850
#define W15RS11P_ID9_009107C0 D_00978FC8
#define W15RS11P_F9_009107C0 func_00916A80
#define W15RS11P_ID10_009107C0 D_00978FD8
#define W15RS11P_F10_009107C0 func_00916CB0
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
extern char W15RS11P_CAT(W15RS11P_ID0_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F0_, @SELF@)();
extern char W15RS11P_CAT(W15RS11P_ID1_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F1_, @SELF@)();
extern char W15RS11P_CAT(W15RS11P_ID2_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F2_, @SELF@)();
extern char W15RS11P_CAT(W15RS11P_ID3_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F3_, @SELF@)();
extern char W15RS11P_CAT(W15RS11P_ID4_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F4_, @SELF@)();
extern char W15RS11P_CAT(W15RS11P_ID5_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F5_, @SELF@)();
extern char W15RS11P_CAT(W15RS11P_ID6_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F6_, @SELF@)();
extern char W15RS11P_CAT(W15RS11P_ID7_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F7_, @SELF@)();
extern char W15RS11P_CAT(W15RS11P_ID8_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F8_, @SELF@)();
extern char W15RS11P_CAT(W15RS11P_ID9_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F9_, @SELF@)();
extern char W15RS11P_CAT(W15RS11P_ID10_, @SELF@)[]; W15RsFunction W15RS11P_CAT(W15RS11P_F10_, @SELF@)();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID0_, @SELF@)), W15RS11P_CAT(W15RS11P_F0_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID1_, @SELF@)), W15RS11P_CAT(W15RS11P_F1_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID2_, @SELF@)), W15RS11P_CAT(W15RS11P_F2_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID3_, @SELF@)), W15RS11P_CAT(W15RS11P_F3_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID4_, @SELF@)), W15RS11P_CAT(W15RS11P_F4_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID5_, @SELF@)), W15RS11P_CAT(W15RS11P_F5_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID6_, @SELF@)), W15RS11P_CAT(W15RS11P_F6_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID7_, @SELF@)), W15RS11P_CAT(W15RS11P_F7_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID8_, @SELF@)), W15RS11P_CAT(W15RS11P_F8_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID9_, @SELF@)), W15RS11P_CAT(W15RS11P_F9_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11P_CAT(W15RS11P_ID10_, @SELF@)), W15RS11P_CAT(W15RS11P_F10_, @SELF@)());
    func_00163B50(&self->sm);
}
