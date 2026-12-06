#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" u8 D_0084A2C0[];
extern "C" char D_007C2DD0[];
extern "C" char D_007C2DE0[];
extern "C" void func_001F94C0(void*);
extern "C" void func_001FA490(void*, void*);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void* func_000D6BE0(int);
extern "C" void* func_00539830(void*, void*, void*, int, int);
extern "C" void CVector_Construct80(void*);
extern "C" void CVector_Destruct84(void*);
extern "C" char* CVector_Construct79(char* self, int a, int b) {
    *(int*)self = a;
    *(int*)(self + 4) = b;
    char* s1 = self + 0x10;
    *(void**)(self + 0x1C) = D_0084A2C0;
    func_001F94C0(s1);
    *(void**)(s1 + 0x1C) = D_0084A2C0;
    func_001F94C0(s1 + 0x10);
    func_000DB420(s1, D_007C2DD0);
    func_000DB420(s1 + 0x10, D_007C2DD0);
    func_001FA490(s1 + 0x20, D_007C2DE0);
    *(int*)(s1 + 0x60) = 0;
    *(int*)(self + 0x80) = 0;
    int n = *(int*)self;
    *(void**)(self + 0x80) = func_00539830(func_000D6BE0(n * 0x70 + 0x10), (void*)CVector_Construct80, (void*)CVector_Destruct84, 0x70, n);
    return self;
}
/* CVector_Construct79 was func_00433D00 (address 0x00433D00); evidence: analysis/naming/names.csv */
