#include "common.h"
extern "C" void func_000DCC90(void*, const char*);
extern "C" void func_00232C20(void*, const char*);
extern "C" void func_000F98C0(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" char D_007D4FE8[];
extern "C" char D_007D4FF0[];
extern "C" char D_007D4FF8[];
extern "C" char D_007D5000[];
extern "C" char D_007D5008[];
extern "C" int func_00332970(void* self, int, int m) {
    char tmp[16];
    func_000DCC90(tmp, D_007D4FE8);
    switch (m) {
    case 3: func_00232C20(tmp, D_007D4FF0); break;
    case 2: func_00232C20(tmp, D_007D4FF8); break;
    case 1: func_00232C20(tmp, D_007D5000); break;
    case 0: default: func_00232C20(tmp, D_007D5008); break;
    }
    func_000F98C0(self, tmp);
    func_000D2760(tmp, -1);
    return 0;
}
