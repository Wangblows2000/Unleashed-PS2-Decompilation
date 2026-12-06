/* w22: ENM_DAY 0x008ED560. Roles TENTATIVE. */
#include "common.h"
struct W22Lim { u8 unk0[0x24]; f32 unk24; };
struct W22O { u8 unk0[4]; u16 unk4; u8 unk6[0xA3C - 6]; W22Lim* unkA3C; u8 unkA40[0xA50 - 0xA40]; u32 unkA50; };
struct W22S { u8 unk0[0x5C]; f32 unk5C; };
extern "C" W22O* func_00164070(void* a);
extern "C" f32 func_001640A0(void* a);
extern "C" f32 func_001EC4E0(f32 a);
extern "C" void func_008ED600(void* a);
extern "C" void EnmMoleCannon_CStateOverheat_vfunc05_ENM_DAY(W22S* self) {
    W22O* o = func_00164070(self);
    if (o->unkA50) {
        func_008ED600(self);
        o->unk4 |= 1;
    } else {
        self->unk5C += func_001EC4E0(func_001640A0(self));
        if (!(self->unk5C < o->unkA3C->unk24)) {
            func_008ED600(self);
            o->unk4 |= 1;
        }
    }
}
