#include "common.h"
extern "C" char D_00804F40[];
extern "C" void func_000DCC90(void*);
extern "C" void func_00232C20(void*, const void*);
extern "C" int func_000FE040(void*, const char*);
extern "C" void func_000D2760(void*, int);
extern "C" void BasicString_AssignCStr(void*, int);
extern "C" void func_0039C9E0(void*, int, int, int, f32);
extern "C" void func_000DBA30(void*, int, int, int, f32);
extern "C" s32 func_004D6700(char* self, int key, u8 a2, u8 a3, f32 f) {
    char t[16];
    if (!*(u8*)(self + 0x468)) return 0;
    if (*(int*)(self + 0x450) == 0) return 0;
    func_000DCC90(t);
    func_00232C20(t, D_00804F40);
    const char* name;
    if (*(u32*)t & 1) name = *(char**)(t + 8);
    else name = t + 1;
    int idx = func_000FE040(*(void**)(self + 0xAC), name);
    if (idx < 0) {
        func_000D2760(t, -1);
        return 0;
    }
    BasicString_AssignCStr(self + 0x550, key);
    if (*(int*)(self + 0x450) == 2) {
        func_0039C9E0(self + 0x1F0, (*(int**)(self + 0x460))[idx], a2, a3, f);
    } else {
        func_000DBA30(self + 0xB0, (*(int**)(self + 0x460))[idx], a2, a3, f);
    }
    func_000D2760(t, -1);
    return 1;
}
