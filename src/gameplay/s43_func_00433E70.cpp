#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" char D_0084A2C0[];
extern "C" char D_007C2DD0[];
extern "C" char D_007C2DE0[];
extern "C" void func_001F94C0(void*);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" char* CVector_Construct80(char* t) {
    *(void**)(t + 0xC) = D_0084A2C0;
    func_001F94C0(t);
    *(void**)(t + 0x1C) = D_0084A2C0;
    func_001F94C0(t + 0x10);
    func_000DB420(t, D_007C2DD0);
    func_000DB420(t + 0x10, D_007C2DD0);
    func_001FA490(t + 0x20, D_007C2DE0);
    *(int*)(t + 0x60) = 0;
    return t;
}
/* CVector_Construct80 was func_00433E70 (address 0x00433E70); evidence: analysis/naming/names.csv */
