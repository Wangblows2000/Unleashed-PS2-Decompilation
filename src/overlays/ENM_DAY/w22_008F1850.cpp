/* w22: ENM_DAY 0x008F1850. Same shape as func_008F1950 with more forwarded arguments: allocates a 0xA60-byte object (new + out-of-line constructor CEnmSpringShield_Construct_ENM_DAY), stores it at +0xBD0 and sets +0xAB8. Roles TENTATIVE. */
#include "common.h"
extern "C" void* func_0010BB70(void* a);
struct CC_00927D80 { u8 raw[0xA60]; CC_00927D80(void* a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, f32 x, f32 y, f32 z); };
struct W22S { u8 unk0[0x594]; u32 unk594; u8 unk598[0xAB8 - 0x598]; u32 unkAB8; u8 unkABC[0xBD0 - 0xABC]; CC_00927D80* unkBD0; };
extern "C" void func_008F1850(W22S* self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, f32 x, f32 y, f32 z) {
    CC_00927D80* p = new CC_00927D80(func_0010BB70((u8*)self + 0x20), (u8*)self + 0x4D0, a, b, self->unk594, c, d, e, f, x, y, z);
    self->unkBD0 = p;
    self->unkAB8 = 1;
}
