#include "common.h"
extern "C" void* func_0030B110(void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_0030B0B0(void*, void*);
extern "C" void func_0030AFD0(void*, s32);
extern "C" s32 func_00320730(void* self, void* x) {
    s32 l;
    char buf[0x40];
    func_00320730(&l, x);
    func_001FA490(buf, func_0030B110(&l));
    func_0030B0B0(self, buf);
    func_0030AFD0(&l, -1);
    return 0;
}
