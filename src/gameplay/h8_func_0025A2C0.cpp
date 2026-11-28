#include "common.h"
extern "C" char D_00260000[];
extern "C" void func_00539630(s32, s32);
extern "C" void func_0025A2C0(s32* self) {
    self[0] = 0;
    s32 v = self[1];
    if (v != 0) {
        func_00539630(v, (s32)((char*)D_00260000 - 0x5870));
        self[1] = 0;
    }
}
