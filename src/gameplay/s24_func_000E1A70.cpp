#include "common.h"
extern "C" void func_000E1FF0(void* p);
extern "C" void func_0020EC50(void* p, f32 f);
extern "C" int func_000D0760();
extern "C" void func_000E1B50(void* p);
class UnkVirt_000E1A70 { public: char pad[0x110]; virtual void v0(); virtual void v1(); virtual void v2(); char pad2[0x300 - 0x114]; };
struct S { UnkVirt_000E1A70 e[4]; };
extern "C" void func_000E1A70(char* self, f32 f) {
    if (*(u8*)(self + 0xD05)) {
        if (*(u8*)(self + 0xD06)) {
            *(u8*)(self + 0xD06) = 0;
            func_000E1A70(self, f);
        }
        func_000E1FF0(self);
        for (int i = 0; i < 4; i++) {
            if (*(u8*)((int)self + i + 0xC00) == 1) func_0020EC50(&((S*)self)->e[i], f);
            else ((S*)self)->e[i].v2();
        }
        if ((s8)func_000D0760()) func_000E1B50(self);
    }
}
