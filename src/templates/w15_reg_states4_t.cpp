// Family template: registers 4 named entries on the member at +@N0@ (generalises w15_reg_states7 to 4
// entries; ids and factories come from the table below, read from each member's lui/lw and jal fields and
// verified by the relocation compare): virtual call (slot 2) on it with `this`, then 4 x
// func_00161CB0(member, CO(name id), factory()) with a CO_<ctor>_<dtor> temporary built from a u32 id and a
// 32-byte boost::function0-like object returned by value (destroyed inline: manager op 1, vtable = 0);
// finally func_00163B50(member). Interpretation (TENTATIVE): state registration by name. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS4_TABLE
#define DEF_W15RS4_TABLE
#define W15RS4_CAT2(a, b) a##b
#define W15RS4_CAT(a, b) W15RS4_CAT2(a, b)
#define W15RS4_ID0_004A6270 D_00801EF0
#define W15RS4_F0_004A6270 func_004A7800
#define W15RS4_ID1_004A6270 D_00801F08
#define W15RS4_F1_004A6270 func_004A7980
#define W15RS4_ID2_004A6270 D_00801F18
#define W15RS4_F2_004A6270 func_004A7B00
#define W15RS4_ID3_004A6270 D_00801F30
#define W15RS4_F3_004A6270 func_004A7C80
#define W15RS4_ID0_008E8420 D_0093E798
#define W15RS4_F0_008E8420 func_008EA4B0
#define W15RS4_ID1_008E8420 D_0093E7B8
#define W15RS4_F1_008E8420 func_008EA630
#define W15RS4_ID2_008E8420 D_0093E7A8
#define W15RS4_F2_008E8420 func_008EA7B0
#define W15RS4_ID3_008E8420 D_0093E7C8
#define W15RS4_F3_008E8420 func_008EA930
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
extern u32 W15RS4_CAT(W15RS4_ID0_, @SELF@)[]; W15RsFunction W15RS4_CAT(W15RS4_F0_, @SELF@)();
extern u32 W15RS4_CAT(W15RS4_ID1_, @SELF@)[]; W15RsFunction W15RS4_CAT(W15RS4_F1_, @SELF@)();
extern u32 W15RS4_CAT(W15RS4_ID2_, @SELF@)[]; W15RsFunction W15RS4_CAT(W15RS4_F2_, @SELF@)();
extern u32 W15RS4_CAT(W15RS4_ID3_, @SELF@)[]; W15RsFunction W15RS4_CAT(W15RS4_F3_, @SELF@)();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS4_CAT(W15RS4_ID0_, @SELF@)[0]), W15RS4_CAT(W15RS4_F0_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS4_CAT(W15RS4_ID1_, @SELF@)[0]), W15RS4_CAT(W15RS4_F1_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS4_CAT(W15RS4_ID2_, @SELF@)[0]), W15RS4_CAT(W15RS4_F2_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS4_CAT(W15RS4_ID3_, @SELF@)[0]), W15RS4_CAT(W15RS4_F3_, @SELF@)());
    func_00163B50(&self->sm);
}
