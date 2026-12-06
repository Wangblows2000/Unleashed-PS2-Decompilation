#include "common.h"
extern "C" void func_0067EB10(void* d, const void* s, int n);
extern "C" char* func_00681F90(char*, const char*, int);
extern "C" u8 D_00815348[];
extern "C" const s32 D_0087282C __attribute__((section(".sdata")));
extern "C" u8 D_00768680[];
extern "C" u8 D_007686C0[];
extern "C" u8 D_007686F0[];
extern "C" u8 D_00768720[];
extern "C" void func_004F77E0(char* s, const char* name, s16 id) {
    char* p = s + 0x34;
    func_0067EB10(p, D_00815348, 4);
    *(s16*)(p + 6) = id;
    *(s32*)(p + 0xC) = D_0087282C;
    func_0067EB10(p + 0x10, D_00768680, 0x40);
    func_0067EB10(p + 0x50, D_007686C0, 0x30);
    func_0067EB10(p + 0x80, D_007686F0, 0x30);
    func_0067EB10(p + 0xB0, D_00768720, 0x10);
    func_00681F90(p + 0xC0, name, 0x43);
    func_00681F90(p + 0x104, s + 0x3F8, 0x1F);
    if (*(s32*)(s + 0x484)) {
        func_00681F90(p + 0x144, s + 0x440, 0x1F);
    } else {
        func_00681F90(p + 0x144, s + 0x3F8, 0x1F);
    }
    if (*(s32*)(s + 0x4CC)) {
        func_00681F90(p + 0x184, s + 0x488, 0x1F);
    } else {
        func_00681F90(p + 0x184, s + 0x3F8, 0x1F);
    }
}
