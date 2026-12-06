#include "common.h"
extern "C" char D_007D53E8[], D_007D53F8[], D_007D5070[], D_007D5060[], D_007D51D0[], D_007D5080[], D_007D51E0[];
extern "C" s32 D_0087F7C4[];
extern "C" void LoadNcpFilesFromArchive(void*);
extern "C" void* func_00222FE0(void*, void*);
extern "C" void func_00216E00(void*, void*);
extern "C" s32 func_00216E60(void*);
extern "C" void func_00216F00(void*);
extern "C" void func_00217140(void*);
extern "C" void func_00217220(void*);
extern "C" void func_00218350(void*, void*, s32);
extern "C" void func_00332800(void*, void*, s32);
extern "C" void func_000D2760(void*, s32);
extern "C" void ResultUi_LoadProject(char* self) {
    LoadNcpFilesFromArchive(self + 0x150);
    if (D_0087F7C4[0] == 0) func_00216E00(self + 0x1A4, func_00222FE0(self + 0x150, D_007D53E8));
    else func_00216E00(self + 0x1A4, func_00222FE0(self + 0x150, D_007D53F8));
    if (func_00216E60(self + 0x1A4)) {
        func_00216F00(self + 0x1A4);
        func_00217140(self + 0x1A4);
        func_00217220(self + 0x1A4);
        if (D_0087F7C4[0] == 0) {
            func_00218350(self + 0x1A4, D_007D5070, 0);
            func_00218350(self + 0x1A4, D_007D5060, 0);
            u32 i = 0;
            do {
                char t[16];
                func_00332800(t, self, i);
                func_00218350(self + 0x1A4, (*(s32*)t & 1) ? *(char**)(t + 8) : t + 1, 0);
                func_000D2760(t, -1);
                i++;
            } while (i < 8);
            func_00218350(self + 0x1A4, D_007D51D0, 0);
        } else {
            func_00218350(self + 0x1A4, D_007D5080, 0);
            func_00218350(self + 0x1A4, D_007D51E0, 0);
        }
    }
}
/* ResultUi_LoadProject was func_0033BC80 (address 0x0033BC80); evidence: analysis/naming/names.csv */
