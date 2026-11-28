// Family template: registers 11 named entries on the member at +@N0@ (generalises w15_reg_states7 to 11
// entries; ids and factories come from the table below, read from each member's lui/lw and jal fields and
// verified by the relocation compare): virtual call (slot 2) on it with `this`, then 11 x
// func_00161CB0(member, CO(name id), factory()) with a CO_<ctor>_<dtor> temporary built from a u32 id and a
// 32-byte boost::function0-like object returned by value (destroyed inline: manager op 1, vtable = 0);
// finally func_00163B50(member). Interpretation (TENTATIVE): state registration by name. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS11_TABLE
#define DEF_W15RS11_TABLE
#define W15RS11_CAT2(a, b) a##b
#define W15RS11_CAT(a, b) W15RS11_CAT2(a, b)
#define W15RS11_ID0_008E49E0 D_00974928
#define W15RS11_F0_008E49E0 func_008E6720
#define W15RS11_ID1_008E49E0 D_00974938
#define W15RS11_F1_008E49E0 func_008E69C0
#define W15RS11_ID2_008E49E0 D_00974948
#define W15RS11_F2_008E49E0 func_008E6C20
#define W15RS11_ID3_008E49E0 D_00974958
#define W15RS11_F3_008E49E0 func_008E6E10
#define W15RS11_ID4_008E49E0 D_00974968
#define W15RS11_F4_008E49E0 func_008E7040
#define W15RS11_ID5_008E49E0 D_00974978
#define W15RS11_F5_008E49E0 func_008E7270
#define W15RS11_ID6_008E49E0 D_00974988
#define W15RS11_F6_008E49E0 func_008E7520
#define W15RS11_ID7_008E49E0 D_00974998
#define W15RS11_F7_008E49E0 func_008E7780
#define W15RS11_ID8_008E49E0 D_009749A8
#define W15RS11_F8_008E49E0 func_008E7970
#define W15RS11_ID9_008E49E0 D_009749B8
#define W15RS11_F9_008E49E0 func_008E7BA0
#define W15RS11_ID10_008E49E0 D_009749C8
#define W15RS11_F10_008E49E0 func_008E7DD0
#define W15RS11_ID0_008FAA90 D_00976A28
#define W15RS11_F0_008FAA90 func_008FD4A0
#define W15RS11_ID1_008FAA90 D_00976A38
#define W15RS11_F1_008FAA90 func_008FD740
#define W15RS11_ID2_008FAA90 D_00976A48
#define W15RS11_F2_008FAA90 func_008FD9A0
#define W15RS11_ID3_008FAA90 D_00976A58
#define W15RS11_F3_008FAA90 func_008FDB90
#define W15RS11_ID4_008FAA90 D_00976A68
#define W15RS11_F4_008FAA90 func_008FDDC0
#define W15RS11_ID5_008FAA90 D_00976A78
#define W15RS11_F5_008FAA90 func_008FDFF0
#define W15RS11_ID6_008FAA90 D_00976A88
#define W15RS11_F6_008FAA90 func_008FE2A0
#define W15RS11_ID7_008FAA90 D_00976A98
#define W15RS11_F7_008FAA90 func_008FE500
#define W15RS11_ID8_008FAA90 D_00976AA8
#define W15RS11_F8_008FAA90 func_008FE6F0
#define W15RS11_ID9_008FAA90 D_00976AB8
#define W15RS11_F9_008FAA90 func_008FE920
#define W15RS11_ID10_008FAA90 D_00976AC8
#define W15RS11_F10_008FAA90 func_008FEB50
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
extern u32 W15RS11_CAT(W15RS11_ID0_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F0_, @SELF@)();
extern u32 W15RS11_CAT(W15RS11_ID1_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F1_, @SELF@)();
extern u32 W15RS11_CAT(W15RS11_ID2_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F2_, @SELF@)();
extern u32 W15RS11_CAT(W15RS11_ID3_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F3_, @SELF@)();
extern u32 W15RS11_CAT(W15RS11_ID4_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F4_, @SELF@)();
extern u32 W15RS11_CAT(W15RS11_ID5_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F5_, @SELF@)();
extern u32 W15RS11_CAT(W15RS11_ID6_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F6_, @SELF@)();
extern u32 W15RS11_CAT(W15RS11_ID7_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F7_, @SELF@)();
extern u32 W15RS11_CAT(W15RS11_ID8_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F8_, @SELF@)();
extern u32 W15RS11_CAT(W15RS11_ID9_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F9_, @SELF@)();
extern u32 W15RS11_CAT(W15RS11_ID10_, @SELF@)[]; W15RsFunction W15RS11_CAT(W15RS11_F10_, @SELF@)();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID0_, @SELF@)[0]), W15RS11_CAT(W15RS11_F0_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID1_, @SELF@)[0]), W15RS11_CAT(W15RS11_F1_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID2_, @SELF@)[0]), W15RS11_CAT(W15RS11_F2_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID3_, @SELF@)[0]), W15RS11_CAT(W15RS11_F3_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID4_, @SELF@)[0]), W15RS11_CAT(W15RS11_F4_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID5_, @SELF@)[0]), W15RS11_CAT(W15RS11_F5_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID6_, @SELF@)[0]), W15RS11_CAT(W15RS11_F6_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID7_, @SELF@)[0]), W15RS11_CAT(W15RS11_F7_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID8_, @SELF@)[0]), W15RS11_CAT(W15RS11_F8_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID9_, @SELF@)[0]), W15RS11_CAT(W15RS11_F9_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS11_CAT(W15RS11_ID10_, @SELF@)[0]), W15RS11_CAT(W15RS11_F10_, @SELF@)());
    func_00163B50(&self->sm);
}
