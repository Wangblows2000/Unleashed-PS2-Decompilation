#include "common.h"
extern "C" void CPlayerSpeed_Construct(void* p);
extern "C" void func_001FA490(void* p, void* s);
extern "C" void func_000E5580(void* p, int n);
extern "C" u8 D_0084E940[];
extern "C" u8 D_0084E970[];
extern "C" char D_007C2DE0[];
extern "C" char* CSonic_Construct(char* self) {
    CPlayerSpeed_Construct(self);
    *(void**)(self + 0x1C) = D_0084E940;
    *(void**)(self + 0x48) = D_0084E970;
    *(u8*)(self + 0x390) = 0;
    *(int*)(self + 0x394) = 0;
    *(int*)(self + 0x398) = 0;
    *(int*)(self + 0x39C) = 0;
    *(int*)(self + 0x3A0) = 0;
    *(int*)(self + 0x3A4) = 0;
    *(int*)(self + 0x3A8) = 0;
    *(int*)(self + 0x3AC) = 0;
    *(int*)(self + 0x3B0) = 0;
    char* p = self + 0x3C0;
    do {
        *(int*)p = -1;
        func_001FA490(p + 0x10, D_007C2DE0);
        *(int*)(p + 0x50) = 0;
        *(int*)(p + 0x54) = 0;
        *(u8*)(p + 0x58) = 1;
        p += 0x60;
    } while (p < self + 0x540);
    func_000E5580(self, 5);
    return self;
}
/* CSonic_Construct was func_001BF2F0 (address 0x001BF2F0); evidence: analysis/naming/names.csv */
