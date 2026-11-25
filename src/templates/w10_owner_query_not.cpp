// Family template: returns !func_@A1@(e, &this->unk60, e->unkC34->f20) where e = func_@A0@() (owner object); the
// result is truncated to u8 and returned as int. Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
struct W10OqParam_@SELF@ {
    u8 unk0[0x20];
    f32 unk20;
};
struct W10OqOwner_@SELF@ {
    u8 unk0[0xC34];
    W10OqParam_@SELF@* unkC34;
};
extern "C" W10OqOwner_@SELF@* func_@A0@();
extern "C" s32 func_@A1@(W10OqOwner_@SELF@* e, void* p, f32 v);
extern "C" s32 func_@SELF@(u8* self) {
    W10OqOwner_@SELF@* e = func_@A0@();
    return (u8)!func_@A1@(e, self + 0x60, e->unkC34->unk20);
}
