#include "common.h"
struct O { u8 unk0[4]; u16 unk4; u8 pad[0x4D0 - 6]; u8 unk4D0[0xF0]; f32 unk5C0; f32 unk5C4; };
extern "C" void func_0099C5F0(O*);
extern "C" void func_00279180(O*);
extern "C" void func_0023B010(O*, void*);
extern "C" void func_002784C0(O*);
extern "C" void func_0099CBF0(O* s) {
    s->unk5C0 = s->unk5C0 + 1.0f;
    func_0099C5F0(s);
    if (!(s->unk5C0 < s->unk5C4)) {
        s->unk4 |= 1;
    } else {
        func_00279180(s);
        func_0023B010(s, s->unk4D0);
        func_002784C0(s);
    }
}
