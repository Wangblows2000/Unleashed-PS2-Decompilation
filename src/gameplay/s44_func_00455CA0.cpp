#include "common.h"
struct S44Z { char pad[0x17C]; s32 m; };
extern "C" void func_00501290(s32);
extern "C" void func_00455CA0(S44Z* self) {
    s32 m = self->m;
    if (m >= 0) {
        switch (m) {
        case 0: func_00501290(0); break;
        case 1: func_00501290(2); break;
        case 2: func_00501290(1); break;
        }
    }
}
