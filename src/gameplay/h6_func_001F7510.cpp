#include "common.h"
extern "C" void func_001F8B90(f32* out, u8* src);
extern "C" void func_001F7510(u8* self, f32* a1) {
    f32 t[4];
    func_001F8B90(t, self + 0x10);
    a1[0] = t[0];
    a1[1] = t[1];
    a1[2] = t[2];
    a1[3] = t[3];
}
