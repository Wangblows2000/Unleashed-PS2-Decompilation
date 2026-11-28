#include "common.h"
struct RC { virtual ~RC() {} u16 unk4; s16 unk6; };
struct O { u8 unk0[0x63C]; RC* unk63C; u8 pad[0x644 - 0x640]; s32 unk644; s32 unk648; };
extern "C" void func_0023AF60(O*, s32);
extern "C" void func_00998C70(O* s) {
    func_0023AF60(s, s->unk648);
    RC* p = s->unk63C;
    if (p->unk4 != 0) {
        if (--p->unk6 == 0) delete p;
    }
    s->unk63C = 0;
    func_0023AF60(s, s->unk644);
}
