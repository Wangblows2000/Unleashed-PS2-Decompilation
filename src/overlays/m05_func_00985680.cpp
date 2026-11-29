#include "common.h"
struct T36 { u8 b[36]; };
struct T8 { u8 b[8]; };
extern "C" T36 D_0098E2D0[][3];
extern "C" T8 D_0098DE10[][3];
struct S {
    u8 p0[0x4D0]; u8 u4D0[0x510 - 0x4D0]; u8 u510[0x594 - 0x510]; s32 w594; u8 p1[0xEDC - 0x598]; s32 wEDC[2][3];
};
static inline bool lt2(s32 i) { return i < 2; }
extern "C" void func_003FA650(s32, s32, s32, s32, s32, void*, s32, T8*, T36*, void*);
extern "C" void func_00985680(S* s, s32 a1, s32 a2, s32 a3, s32 a4, s32 i, s32 j) {
    if (i < 0 || !lt2(i)) return;
    func_003FA650(s->wEDC[i][j], a1, a2, a3, a4, s->u4D0, s->w594, &D_0098DE10[i][j], &D_0098E2D0[i][j], s->u510);
}
