#include "common.h"
extern "C" u8 D_007F2A28[], D_007F2A38[];
extern "C" f32 D_00873504, D_00871DC8;
extern "C" void func_00219E90(void* p, s32 a, void* s1, void* s2);
extern "C" f32 func_00317410(void* p);
extern "C" void func_003171F0(void* p, int k);
struct L42 {
    char pad[8];
    L42(s32 a) { func_00219E90(this, a, D_007F2A28, D_007F2A38); }
    ~L42() { func_003171F0(this, -1); }
};
extern "C" f32 func_003CB2E0(char* t) {
    if (*(u8*)(t + 0xBFC) != 2) return 0.0f;
    L42 l(*(s32*)(t + 0x86C));
    f32 r = func_00317410(&l) - D_00873504;
    if (r < 224.0f) r = -D_00871DC8;
    return r;
}
