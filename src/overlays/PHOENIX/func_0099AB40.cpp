#include "common.h"
struct O { u8 unk0[0x1118]; s32 unk1118; };
extern "C" s32 func_0038A810(O*);
extern "C" void func_00988EB0(O*);
extern "C" void func_0099AB40(O* s) {
    if (func_0038A810(s) == 0) {
        if (s->unk1118 == 0) {
            func_00988EB0(s);
            s->unk1118 = 1;
        }
    }
}
