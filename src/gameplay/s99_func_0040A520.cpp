#include "common.h"
extern "C" char D_0084A2C0[];
extern "C" char D_007F6E20[];
extern "C" void func_0040A6C0(void*, int);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D7DF0(void*, void*, void*, void*);
extern "C" void* func_001090D0(void*, int);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_00409620(void*, int);
extern "C" void func_001FA0B0(void*, void*);
extern "C" void* func_00109540(void*, int);
extern "C" void func_001FE260(void*, void*);
extern "C" int func_0040A620(void*);
struct L { char b30[16]; char b40[16]; char pad[0x30]; };
extern "C" void func_0040A520(char* self, f32 a) {
    L l;
    f32 d = a / *(f32*)(self + 0x1A4);
    func_0040A6C0(self, 2);
    f32 r = *(f32*)(self + 0x214) - d;
    *(f32*)(self + 0x214) = r;
    if (r <= 0.0f) {
        *(f32*)(self + 0x214) = 0.0f;
        *(u8*)(self + 0x210) = 0;
        *(u8*)(self + 0x211) = 0;
    }
    func_003D83D0(self + 0x1E4, *(f32*)(self + 0x214));
    func_003D7DF0(self + 0x1AC, D_007F6E20, l.b40, self + 0xC0);
    func_002152F0(func_001090D0(self, 0), l.b40);
    func_00409620(l.b30, *(int*)(self + 0x19C));
    func_001FA0B0(l.b40, l.b30);
    *(void**)(l.b30 + 0xC) = D_0084A2C0;
    func_001FE260(func_00109540(self, 0), l.b40);
    if (func_0040A620(self)) {
        *(u8*)(self + 0x210) = 1;
        *(u8*)(self + 0x211) = 0;
    }
}
