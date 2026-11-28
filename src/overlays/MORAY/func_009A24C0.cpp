#include "common.h"
struct RC { virtual ~RC() {} u16 unk4; s16 unk6; };
struct O { u8 unk0[0x250]; RC* unk250; s32 unk254; };
extern "C" void func_0023AF60(O*, s32);
extern "C" void func_009A24C0(O* s) {
    func_0023AF60(s, s->unk254);
    RC* p = s->unk250;
    if (p) {
        if (p->unk4 != 0) {
            if (--p->unk6 == 0) delete p;
        }
        s->unk250 = 0;
    }
}
