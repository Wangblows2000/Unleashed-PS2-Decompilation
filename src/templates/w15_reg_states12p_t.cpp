// Family template: registers 12 named entries on the member at +@N0@ (generalises w15_reg_states7 to 12
// entries; ids and factories come from the table below, read from each member's lui/lw and jal fields and
// verified by the relocation compare): virtual call (slot 2) on it with `this`, then 12 x
// func_00161CB0(member, CO(name string), factory()) with a CO_<ctor>_<dtor> temporary built from a string and a
// 32-byte boost::function0-like object returned by value (destroyed inline: manager op 1, vtable = 0);
// finally func_00163B50(member). Interpretation (TENTATIVE): state registration by name. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15RS12P_TABLE
#define DEF_W15RS12P_TABLE
#define W15RS12P_CAT2(a, b) a##b
#define W15RS12P_CAT(a, b) W15RS12P_CAT2(a, b)
#define W15RS12P_ID0_008EF5D0 D_00975B50
#define W15RS12P_F0_008EF5D0 func_008F2F90
#define W15RS12P_ID1_008EF5D0 D_00975B58
#define W15RS12P_F1_008EF5D0 func_008F3270
#define W15RS12P_ID2_008EF5D0 D_00975B60
#define W15RS12P_F2_008EF5D0 func_008F3520
#define W15RS12P_ID3_008EF5D0 D_00975B68
#define W15RS12P_F3_008EF5D0 func_008F3710
#define W15RS12P_ID4_008EF5D0 D_00975B70
#define W15RS12P_F4_008EF5D0 func_008F3970
#define W15RS12P_ID5_008EF5D0 D_00975B78
#define W15RS12P_F5_008EF5D0 func_008F3B60
#define W15RS12P_ID6_008EF5D0 D_00975B80
#define W15RS12P_F6_008EF5D0 func_008F3D90
#define W15RS12P_ID7_008EF5D0 D_00975B88
#define W15RS12P_F7_008EF5D0 func_008F3FC0
#define W15RS12P_ID8_008EF5D0 D_00975B90
#define W15RS12P_F8_008EF5D0 func_008F4220
#define W15RS12P_ID9_008EF5D0 D_00975B98
#define W15RS12P_F9_008EF5D0 func_008F4410
#define W15RS12P_ID10_008EF5D0 D_00975BA0
#define W15RS12P_F10_008EF5D0 func_008F4600
#define W15RS12P_ID11_008EF5D0 D_00975BA8
#define W15RS12P_F11_008EF5D0 func_008F47F0
#define W15RS12P_ID0_0095D980 D_00980BD8
#define W15RS12P_F0_0095D980 func_00960FB0
#define W15RS12P_ID1_0095D980 D_00980BE0
#define W15RS12P_F1_0095D980 func_00961250
#define W15RS12P_ID2_0095D980 D_00980BE8
#define W15RS12P_F2_0095D980 func_00961480
#define W15RS12P_ID3_0095D980 D_00980BF0
#define W15RS12P_F3_0095D980 func_00961670
#define W15RS12P_ID4_0095D980 D_00980BF8
#define W15RS12P_F4_0095D980 func_00961860
#define W15RS12P_ID5_0095D980 D_00980C00
#define W15RS12P_F5_0095D980 func_00961A90
#define W15RS12P_ID6_0095D980 D_00980C08
#define W15RS12P_F6_0095D980 func_00961CC0
#define W15RS12P_ID7_0095D980 D_00980C10
#define W15RS12P_F7_0095D980 func_00961EB0
#define W15RS12P_ID8_0095D980 D_00980C18
#define W15RS12P_F8_0095D980 func_009620A0
#define W15RS12P_ID9_0095D980 D_00980C20
#define W15RS12P_F9_0095D980 func_00962290
#define W15RS12P_ID10_0095D980 D_00980C30
#define W15RS12P_F10_0095D980 func_00962480
#define W15RS12P_ID11_0095D980 D_00980C38
#define W15RS12P_F11_0095D980 func_00962670
#define W15RS12P_ID0_00967EC0 D_00981C70
#define W15RS12P_F0_00967EC0 func_0096B370
#define W15RS12P_ID1_00967EC0 D_00981C78
#define W15RS12P_F1_00967EC0 func_0096B610
#define W15RS12P_ID2_00967EC0 D_00981C80
#define W15RS12P_F2_00967EC0 func_0096B870
#define W15RS12P_ID3_00967EC0 D_00981C88
#define W15RS12P_F3_00967EC0 func_0096BA60
#define W15RS12P_ID4_00967EC0 D_00981C90
#define W15RS12P_F4_00967EC0 func_0096BC50
#define W15RS12P_ID5_00967EC0 D_00981C98
#define W15RS12P_F5_00967EC0 func_0096BEB0
#define W15RS12P_ID6_00967EC0 D_00981CA0
#define W15RS12P_F6_00967EC0 func_0096C0A0
#define W15RS12P_ID7_00967EC0 D_00981CA8
#define W15RS12P_F7_00967EC0 func_0096C290
#define W15RS12P_ID8_00967EC0 D_00981CB0
#define W15RS12P_F8_00967EC0 func_0096C480
#define W15RS12P_ID9_00967EC0 D_00981CC0
#define W15RS12P_F9_00967EC0 func_0096C6B0
#define W15RS12P_ID10_00967EC0 D_00981CC8
#define W15RS12P_F10_00967EC0 func_0096C8A0
#define W15RS12P_ID11_00967EC0 D_00981CD0
#define W15RS12P_F11_00967EC0 func_0096CA90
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
extern char W15RS12P_CAT(W15RS12P_ID0_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F0_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID1_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F1_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID2_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F2_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID3_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F3_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID4_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F4_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID5_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F5_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID6_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F6_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID7_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F7_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID8_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F8_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID9_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F9_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID10_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F10_, @SELF@)();
extern char W15RS12P_CAT(W15RS12P_ID11_, @SELF@)[]; W15RsFunction W15RS12P_CAT(W15RS12P_F11_, @SELF@)();
void func_00161CB0(W15RsMachine* m, const CO_@A0@_@A1@& name, const W15RsFunction& f);
}
struct W15RsObj_@SELF@ { u8 pad[@N0@]; W15RsMachine sm; };
extern "C" void func_@SELF@(W15RsObj_@SELF@* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID0_, @SELF@)), W15RS12P_CAT(W15RS12P_F0_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID1_, @SELF@)), W15RS12P_CAT(W15RS12P_F1_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID2_, @SELF@)), W15RS12P_CAT(W15RS12P_F2_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID3_, @SELF@)), W15RS12P_CAT(W15RS12P_F3_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID4_, @SELF@)), W15RS12P_CAT(W15RS12P_F4_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID5_, @SELF@)), W15RS12P_CAT(W15RS12P_F5_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID6_, @SELF@)), W15RS12P_CAT(W15RS12P_F6_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID7_, @SELF@)), W15RS12P_CAT(W15RS12P_F7_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID8_, @SELF@)), W15RS12P_CAT(W15RS12P_F8_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID9_, @SELF@)), W15RS12P_CAT(W15RS12P_F9_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID10_, @SELF@)), W15RS12P_CAT(W15RS12P_F10_, @SELF@)());
    func_00161CB0(&self->sm, CO_@A0@_@A1@(W15RS12P_CAT(W15RS12P_ID11_, @SELF@)), W15RS12P_CAT(W15RS12P_F11_, @SELF@)());
    func_00163B50(&self->sm);
}
