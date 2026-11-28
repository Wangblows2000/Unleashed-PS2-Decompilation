#include "common.h"
struct S14Elem { char pad[0x3C0]; s32 f3C0; char pad1[0x10]; char f3D0[0x40]; s32 f410; s32 f414; u8 f418; };
extern char D_007C2DE0[];
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001CA450(char* self) {
    for (s32 i = 0; i < 4; i++) {
        char* e = self + i * 0x60;
        *(s32*)(e + 0x3C0) = -1;
        func_001FA490(e + 0x3D0, D_007C2DE0);
        *(s32*)(e + 0x410) = 0;
        *(s32*)(e + 0x414) = 0;
        *(u8*)(e + 0x418) = 1;
    }
}
