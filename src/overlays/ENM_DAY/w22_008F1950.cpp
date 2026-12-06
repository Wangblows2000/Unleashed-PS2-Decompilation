/* w22: ENM_DAY 0x008F1950. Allocates a 0x9F0-byte object (new + out-of-line constructor CEnmThunderShield_Construct_ENM_DAY), stores it at +0xBD0 and sets +0xAB8. Roles TENTATIVE. */
#include "common.h"
extern "C" void* func_0010BB70(void* a);
struct CC_00929180 { u8 raw[0x9F0]; CC_00929180(void* a, void* b, s32 c, s32 d, u32 e, f32 f, f32 g); };
struct W22S { u8 unk0[0x594]; u32 unk594; u8 unk598[0xAB8 - 0x598]; u32 unkAB8; u8 unkABC[0xBD0 - 0xABC]; CC_00929180* unkBD0; };
extern "C" void func_008F1950(W22S* self, s32 a, s32 b, f32 f, f32 g) {
    CC_00929180* p = new CC_00929180(func_0010BB70((u8*)self + 0x20), (u8*)self + 0x4D0, a, b, self->unk594, f, g);
    self->unkBD0 = p;
    self->unkAB8 = 1;
}
