#include "common.h"
extern "C" void TObject_Construct(void* t);
extern "C" void func_000D2930(void* t);
extern "C" void func_000DA100(void* t);
extern "C" void func_0020EDC0(void* t);
extern "C" void func_00113070(void* t, int a, int b, int c, int d, int e);
extern "C" void func_000DA920(void* t, int a, int b, int c, int d, int e);
extern "C" u8 D_0084B070[];
extern s32 D_00870A5C;
extern char* D_00872D94;
extern "C" char* func_001127D0(char* t, int a1, int a2, int a3, int a4, int a5, int a6, int a7) {
    TObject_Construct(t);
    *(void**)(t + 0x1C) = D_0084B070;
    *(s16*)(t + 0x34) = 0;
    *(s32*)(t + 0x40) = -1;
    func_000D2930(t + 0x74);
    func_000D2930(t + 0xA0);
    func_000D2930(t + 0xCC);
    func_000DA100(t + 0xF8);
    func_0020EDC0(t + 0x110);
    *(s32*)(t + 0x194) = 1;
    *(s32*)t = D_00870A5C;
    func_00113070(t, a2, a3, a4, a5, a6);
    func_000DA920(t + 0xF8, *(s32*)(t + 0x68), a5, *(s32*)(D_00872D94 + 0x694), *(s32*)(D_00872D94 + 0x698), a7);
    *(s32*)(t + 0x190) = 1;
    return t;
}
