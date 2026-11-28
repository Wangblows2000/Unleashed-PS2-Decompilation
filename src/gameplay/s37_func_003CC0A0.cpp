#include "common.h"
extern "C" int func_003CC130(void* a);
extern "C" int func_003CC160(void* a);
extern "C" f32 D_00870088;
extern "C" f32 D_0087008C;
extern "C" void func_003CC0A0(char* self) {
    if (func_003CC130(self) != 0) {
        f32 v = *(f32*)(self + 0x12C0) - D_00870088;
        *(f32*)(self + 0x12C0) = v;
        if (v < 0.0f) *(f32*)(self + 0x12C0) = 0.0f;
    }
    if (func_003CC160(self) == 0) {
        *(f32*)(self + 0x12C4) = *(f32*)(self + 0x12C4) + D_0087008C;
        f32 m = *(f32*)(self + 0x12C8);
        if (!(*(f32*)(self + 0x12C4) <= m)) *(f32*)(self + 0x12C4) = m;
    }
}
