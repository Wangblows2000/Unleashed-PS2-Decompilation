#include "common.h"
extern "C" int func_0040CE00(void* p);
extern "C" void func_003D8670(void* p, f32 f);
extern "C" void func_0040CC40(char* self) {
    f32 f = (f32)func_0040CE00(self) / 4.0f;
    if (*(int*)(self + 0x1A8) == 3) f = 7.5f;
    for (unsigned i = 0; i < 3; i++) {
        func_003D8670(self + i * 16 + 0x258, f);
    }
}
