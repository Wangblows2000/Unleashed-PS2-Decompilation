#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void* p);
extern "C" void func_001FA490(void* p, void* q);
extern "C" u8 D_007C2DE0[]; extern "C" u8 D_007C2DD0[];
extern "C" CVector func_000DB420(void* a, void* b);
extern "C" char* CVector_Construct22(char* s) {
    *(void**)(s + 0x4C) = D_0084A2C0;
    func_001F94C0(s + 0x40);
    func_001FA490(s, D_007C2DE0);
    func_000DB420(s + 0x40, D_007C2DD0);
    return s;
}
/* CVector_Construct22 was func_00245C70 (address 0x00245C70); evidence: analysis/naming/names.csv */
