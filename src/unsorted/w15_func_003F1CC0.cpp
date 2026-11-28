/*
 * func_003F1CC0 -- SLUS_218.46, 148 bytes. State dispatch through a local table of two pointers to VIRTUAL
 * member functions (vtable offsets 0x78/0x7C = slots 28/29, vptr at +0x1C), indexed by the byte at +0x244,
 * called through __ptmf_scall. Same shape as family w10_pmf2_*, but the .rodata PMF constants are
 * {0, 0x78, 0x1C} / {0, 0x7C, 0x1C}. Class layout (non-polymorphic 0x1C-byte base) TENTATIVE; names UNKNOWN.
 */
#include "common.h"
struct W15NpBase { u8 pad[0x1C]; };
struct W15Pmf3F1CC0 : W15NpBase {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
};
extern "C" void func_003F1CC0(W15Pmf3F1CC0* self) {
    void (W15Pmf3F1CC0::*tbl[2])() = { &W15Pmf3F1CC0::v28, &W15Pmf3F1CC0::v29 };
    (self->*tbl[*((u8*)self + 0x244)])();
}
