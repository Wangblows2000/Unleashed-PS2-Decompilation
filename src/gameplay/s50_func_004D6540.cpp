#include "common.h"
extern "C" void func_0039CCB0(void* a, s32 b, void* c, s32 d);
extern "C" void func_000DBC90(void* a, s32 b, void* c, s32 d);
extern "C" void func_005182E0(void* a, void* b);
extern "C" void func_004D6540(void* out, u8* obj, s32 arg) {
    char buf[0x40];
    if (*(s32*)(obj + 0x450) == 2) {
        func_0039CCB0(obj + 0x1F0, arg, buf, 0);
    } else {
        func_000DBC90(obj + 0xB0, arg, buf, 0);
    }
    func_005182E0(out, buf);
}
