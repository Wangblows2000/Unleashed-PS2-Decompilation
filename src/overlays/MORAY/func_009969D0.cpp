#include "common.h"
struct RC { virtual ~RC() {} u16 unk4; s16 unk6; };
struct O { u8 unk0[0x200]; RC* unk200; };
extern "C" void func_00109780(O*);
extern "C" void func_009969D0(O* s) {
    RC* p = s->unk200;
    if (p) {
        if (p->unk4 != 0) {
            if (--p->unk6 == 0) delete p;
        }
        s->unk200 = 0;
    }
    func_00109780(s);
}
