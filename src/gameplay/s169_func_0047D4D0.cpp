#include "common.h"
struct S { char pad[0x180]; s32 f180; char pad2[0x18C - 0x184]; u8 b18C; char pad3[0x508 - 0x18D]; u8 b508; char pad4[0x608 - 0x509]; s32 f608; };
extern "C" void func_00119AD0(void*);
extern "C" int func_0047D4D0(S* s, void* a) {
    func_00119AD0(a);
    if (s->f180 == 0) s->b18C = 1;
    s->f608 = 0;
    s->b508 = 1;
    return 0;
}
