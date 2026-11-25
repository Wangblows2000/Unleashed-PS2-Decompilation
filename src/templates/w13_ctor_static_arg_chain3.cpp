// Family template: out-of-line MW constructor of C_@A1@(a) over a three-level class chain: the base CC_000E4520
// (vptr at +0x1C, a u16 flag word at +4) is built out of line from a value returned by func_000E5540(obj, 0x11),
// where obj is the cached function-local static D_00877120 (ctor func_000E4C90, dtor func_000E4CE0, registered
// with __register_global_object through the per-translation-unit node D_@A2@; guard/cache in small data, same as
// w4_two_cached_statics_then_query); the middle class C_@A0@ stores a at +0x20 and sets flag 8 at +4; C_@A1@ stores -1
// at +0x28. Field meanings and real names unknown.
// SYMBOL: __ct__10C_@A1@FPv
#include "common.h"
#ifndef DEF_W13_CTOR_STATIC_ARG_CHAIN3
#define DEF_W13_CTOR_STATIC_ARG_CHAIN3
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000E4C90(void* obj);
extern "C" void func_000E4CE0(void* obj, s32 flags);
extern "C" void* func_000E5540(void* obj, s32 id);
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
struct CC_000E4520 {
    u32 unk0;
    u16 unk4;
    u8 unk6[0x16];
    CC_000E4520(void* x);
    virtual void unk_v0();
};
#endif
extern u8 D_@A2@[];
static inline void* W13GetStatic_@SELF@() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            func_000E4C90(D_00877120);
            __register_global_object(D_00877120, (void*)func_000E4CE0, D_@A2@);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
struct C_@A0@ : CC_000E4520 {
    void* unk20;
    C_@A0@(void* x, void* a) : CC_000E4520(x), unk20(a) { unk4 |= 8; }
    virtual void unk_v0();
};
struct C_@A1@ : C_@A0@ {
    u32 unk24;
    s32 unk28;
    C_@A1@(void* a);
    virtual void unk_v0();
};
C_@A1@::C_@A1@(void* a) : C_@A0@(func_000E5540(W13GetStatic_@SELF@(), 0x11), a) {
    unk28 = -1;
}
