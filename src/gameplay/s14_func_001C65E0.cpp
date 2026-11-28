#include "common.h"
struct S14Self { char pad[0x170]; void* f170; };
struct S14Tmp { char b[0x40]; };
extern "C" s32 func_0018E960(void*);
extern "C" void func_001FA490(S14Tmp*, void*);
extern "C" void func_001C6650(void*, void*, s32, s32, S14Tmp*, void*, s32);
extern "C" void func_001C65E0(S14Self* self, char* a) {
    if (!func_0018E960(self->f170)) {
        S14Tmp t;
        func_001FA490(&t, a + 0x20);
        func_001C6650(self, a + 0x10, *(s32*)(a + 0x18), *(s32*)(a + 0x1C), &t, a + 0x60, *(s32*)(a + 0x78));
    }
}
