// Family template: registers 10 named entries on the member at +@N0@ (generalises w15_reg_states7 to 10
// entries; ids and factories come from the table below, read from each member's lui/lw and jal fields and
// verified by the relocation compare): virtual call (slot 2) on it with `this`, then 10 x
// func_00161CB0(member, CO(name string), factory()) with a CO_<ctor>_<dtor> temporary built from a string and a
// 32-byte boost::function0-like object returned by value (destroyed inline: manager op 1, vtable = 0);
// finally func_00163B50(member). Interpretation (TENTATIVE): state registration by name. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS10P_TABLE
#define DEF_W15RS10P_TABLE
#define W15RS10P_CAT2(a, b) a##b
#define W15RS10P_CAT(a, b) W15RS10P_CAT2(a, b)
#define W15RS10P_ID0_00908550 D_00978290
#define W15RS10P_F0_00908550 func_0090B050
#define W15RS10P_ID1_00908550 D_009782B0
#define W15RS10P_F1_00908550 func_0090B2F0
#define W15RS10P_ID2_00908550 D_009782B8
#define W15RS10P_F2_00908550 func_0090B4E0
#define W15RS10P_ID3_00908550 D_009782C0
#define W15RS10P_F3_00908550 func_0090B6D0
#define W15RS10P_ID4_00908550 D_009782D0
#define W15RS10P_F4_00908550 func_0090B8C0
#define W15RS10P_ID5_00908550 D_009782D8
#define W15RS10P_F5_00908550 func_0090BAB0
#define W15RS10P_ID6_00908550 D_009782E0
#define W15RS10P_F6_00908550 func_0090BCA0
#define W15RS10P_ID7_00908550 D_009782E8
#define W15RS10P_F7_00908550 func_0090BE90
#define W15RS10P_ID8_00908550 D_009782F0
#define W15RS10P_F8_00908550 func_0090C080
#define W15RS10P_ID9_00908550 D_009782F8
#define W15RS10P_F9_00908550 func_0090C270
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
extern char W15RS10P_CAT(W15RS10P_ID0_, @SELF@)[]; W15RsFunction W15RS10P_CAT(W15RS10P_F0_, @SELF@)();
extern char W15RS10P_CAT(W15RS10P_ID1_, @SELF@)[]; W15RsFunction W15RS10P_CAT(W15RS10P_F1_, @SELF@)();
extern char W15RS10P_CAT(W15RS10P_ID2_, @SELF@)[]; W15RsFunction W15RS10P_CAT(W15RS10P_F2_, @SELF@)();
extern char W15RS10P_CAT(W15RS10P_ID3_, @SELF@)[]; W15RsFunction W15RS10P_CAT(W15RS10P_F3_, @SELF@)();
extern char W15RS10P_CAT(W15RS10P_ID4_, @SELF@)[]; W15RsFunction W15RS10P_CAT(W15RS10P_F4_, @SELF@)();
extern char W15RS10P_CAT(W15RS10P_ID5_, @SELF@)[]; W15RsFunction W15RS10P_CAT(W15RS10P_F5_, @SELF@)();
extern char W15RS10P_CAT(W15RS10P_ID6_, @SELF@)[]; W15RsFunction W15RS10P_CAT(W15RS10P_F6_, @SELF@)();
extern char W15RS10P_CAT(W15RS10P_ID7_, @SELF@)[]; W15RsFunction W15RS10P_CAT(W15RS10P_F7_, @SELF@)();
extern char W15RS10P_CAT(W15RS10P_ID8_, @SELF@)[]; W15RsFunction W15RS10P_CAT(W15RS10P_F8_, @SELF@)();
extern char W15RS10P_CAT(W15RS10P_ID9_, @SELF@)[]; W15RsFunction W15RS10P_CAT(W15RS10P_F9_, @SELF@)();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS10P_CAT(W15RS10P_ID0_, @SELF@)), W15RS10P_CAT(W15RS10P_F0_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS10P_CAT(W15RS10P_ID1_, @SELF@)), W15RS10P_CAT(W15RS10P_F1_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS10P_CAT(W15RS10P_ID2_, @SELF@)), W15RS10P_CAT(W15RS10P_F2_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS10P_CAT(W15RS10P_ID3_, @SELF@)), W15RS10P_CAT(W15RS10P_F3_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS10P_CAT(W15RS10P_ID4_, @SELF@)), W15RS10P_CAT(W15RS10P_F4_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS10P_CAT(W15RS10P_ID5_, @SELF@)), W15RS10P_CAT(W15RS10P_F5_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS10P_CAT(W15RS10P_ID6_, @SELF@)), W15RS10P_CAT(W15RS10P_F6_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS10P_CAT(W15RS10P_ID7_, @SELF@)), W15RS10P_CAT(W15RS10P_F7_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS10P_CAT(W15RS10P_ID8_, @SELF@)), W15RS10P_CAT(W15RS10P_F8_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS10P_CAT(W15RS10P_ID9_, @SELF@)), W15RS10P_CAT(W15RS10P_F9_, @SELF@)());
    func_00163B50(&self->sm);
}
