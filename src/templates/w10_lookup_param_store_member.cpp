// Family template: looks up a parameter node (func_@A0@(1, @N0@), then func_@A1@(node, 4), func_@A1@(node, 0)),
// wraps it in a scoped local CO_@A2@_@A3@ (constructor from the node, destructor called with -1), passes its word
// at +0x14 to func_@A4@(D_@A5@, ...) and stores D_@A5@->unk@N1@ into this->unk@N2@. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct CO_@A2@_@A3@ {
    u32 unk0[5];
    u32 unk14;
    u32 unk18[6];
    CO_@A2@_@A3@(void* node);
    ~CO_@A2@_@A3@();
};
struct W10LpGlobal_@SELF@ {
    u8 unk0[@N1@];
    u32 val;
};
struct W10LpObj_@SELF@ {
    u8 unk0[@N2@];
    u32 val;
};
extern "C" W10LpGlobal_@SELF@* D_@A5@;
extern "C" void* func_@A0@(s32 a, s32 b);
extern "C" void* func_@A1@(void* node, s32 i);
extern "C" void func_@A4@(W10LpGlobal_@SELF@* g, u32 v);
extern "C" void func_@SELF@(W10LpObj_@SELF@* self) {
    CO_@A2@_@A3@ p(func_@A1@(func_@A1@(func_@A0@(1, @N0@), 4), 0));
    func_@A4@(D_@A5@, p.unk14);
    self->val = D_@A5@->val;
}
