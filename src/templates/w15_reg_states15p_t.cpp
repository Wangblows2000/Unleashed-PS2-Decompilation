// Family template: registers 15 named entries on the member at +@N0@ (generalises w15_reg_states7 to 15
// entries; ids and factories come from the table below, read from each member's lui/lw and jal fields and
// verified by the relocation compare): virtual call (slot 2) on it with `this`, then 15 x
// func_00161CB0(member, CO(name string), factory()) with a CO_<ctor>_<dtor> temporary built from a string and a
// 32-byte boost::function0-like object returned by value (destroyed inline: manager op 1, vtable = 0);
// finally func_00163B50(member). Interpretation (TENTATIVE): state registration by name. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS15P_TABLE
#define DEF_W15RS15P_TABLE
#define W15RS15P_CAT2(a, b) a##b
#define W15RS15P_CAT(a, b) W15RS15P_CAT2(a, b)
#define W15RS15P_ID0_009299C0 D_0097BB28
#define W15RS15P_F0_009299C0 func_0092CB90
#define W15RS15P_ID1_009299C0 D_0097BB30
#define W15RS15P_F1_009299C0 func_0092CE30
#define W15RS15P_ID2_009299C0 D_0097BB38
#define W15RS15P_F2_009299C0 func_0092D090
#define W15RS15P_ID3_009299C0 D_0097BB40
#define W15RS15P_F3_009299C0 func_0092D2C0
#define W15RS15P_ID4_009299C0 D_0097BB48
#define W15RS15P_F4_009299C0 func_0092D4B0
#define W15RS15P_ID5_009299C0 D_0097BB50
#define W15RS15P_F5_009299C0 func_0092D6A0
#define W15RS15P_ID6_009299C0 D_0097BB58
#define W15RS15P_F6_009299C0 func_0092D890
#define W15RS15P_ID7_009299C0 D_0097BB60
#define W15RS15P_F7_009299C0 func_0092DA80
#define W15RS15P_ID8_009299C0 D_0097BB68
#define W15RS15P_F8_009299C0 func_0092DCB0
#define W15RS15P_ID9_009299C0 D_0097BB70
#define W15RS15P_F9_009299C0 func_0092DEA0
#define W15RS15P_ID10_009299C0 D_0097BB78
#define W15RS15P_F10_009299C0 func_0092E090
#define W15RS15P_ID11_009299C0 D_0097BB80
#define W15RS15P_F11_009299C0 func_0092E280
#define W15RS15P_ID12_009299C0 D_0097BB90
#define W15RS15P_F12_009299C0 func_0092E470
#define W15RS15P_ID13_009299C0 D_0097BB98
#define W15RS15P_F13_009299C0 func_0092E6D0
#define W15RS15P_ID14_009299C0 D_0097BBA0
#define W15RS15P_F14_009299C0 func_0092E8C0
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
extern char W15RS15P_CAT(W15RS15P_ID0_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F0_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID1_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F1_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID2_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F2_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID3_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F3_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID4_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F4_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID5_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F5_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID6_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F6_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID7_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F7_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID8_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F8_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID9_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F9_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID10_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F10_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID11_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F11_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID12_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F12_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID13_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F13_, @SELF@)();
extern char W15RS15P_CAT(W15RS15P_ID14_, @SELF@)[]; W15RsFunction W15RS15P_CAT(W15RS15P_F14_, @SELF@)();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID0_, @SELF@)), W15RS15P_CAT(W15RS15P_F0_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID1_, @SELF@)), W15RS15P_CAT(W15RS15P_F1_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID2_, @SELF@)), W15RS15P_CAT(W15RS15P_F2_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID3_, @SELF@)), W15RS15P_CAT(W15RS15P_F3_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID4_, @SELF@)), W15RS15P_CAT(W15RS15P_F4_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID5_, @SELF@)), W15RS15P_CAT(W15RS15P_F5_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID6_, @SELF@)), W15RS15P_CAT(W15RS15P_F6_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID7_, @SELF@)), W15RS15P_CAT(W15RS15P_F7_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID8_, @SELF@)), W15RS15P_CAT(W15RS15P_F8_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID9_, @SELF@)), W15RS15P_CAT(W15RS15P_F9_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID10_, @SELF@)), W15RS15P_CAT(W15RS15P_F10_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID11_, @SELF@)), W15RS15P_CAT(W15RS15P_F11_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID12_, @SELF@)), W15RS15P_CAT(W15RS15P_F12_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID13_, @SELF@)), W15RS15P_CAT(W15RS15P_F13_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS15P_CAT(W15RS15P_ID14_, @SELF@)), W15RS15P_CAT(W15RS15P_F14_, @SELF@)());
    func_00163B50(&self->sm);
}
