#include "common.h"
class CO_001F46C0_001F4700 { public: char pad[0xC]; CO_001F46C0_001F4700(); ~CO_001F46C0_001F4700(); };
class CO_003058B0_00305810 { public: char pad[4]; CO_003058B0_00305810(int); ~CO_003058B0_00305810(); };
struct L {
    int a; const char* n; CO_001F46C0_001F4700 o; int z;
    L(int a_, const char* n_);
};
extern "C" int D_00872F70;
extern "C" char D_007CE6C8[];
extern "C" char D_007CE6D8[];
extern "C" char D_007CE6E8[];
extern "C" char D_007CE6F0[];
extern "C" char D_007CE708[];
extern "C" char D_007CE710[];
extern "C" char D_007CE718[];
extern "C" CO_001F46C0_001F4700 WorldMap_SqRegisterClassType(int, const char*, int);
extern "C" void SquirrelObject_OperatorAssign(void*, const CO_001F46C0_001F4700&);
extern "C" void func_002CB740(char*, const char*, int);
extern "C" void func_002CB6D0(int, const char*, int);
extern "C" void func_002CB660(int, const char*, int);
extern "C" void func_002CB5F0(char*, const char*, int);
extern "C" void func_00305900(char*, const CO_003058B0_00305810&);
extern "C" void func_002CB580(char*, const char*, int);
extern "C" void func_002CB510(char*, const char*, int);
inline L::L(int a_, const char* n_) : a(a_), n(n_) { z = 0; SquirrelObject_OperatorAssign(&o, WorldMap_SqRegisterClassType(a, n, 0)); }
extern "C" void func_002C8120(char* s) {
    L l(D_00872F70, D_007CE6C8);
    func_002CB740(s, D_007CE6D8, 0);
    func_002CB6D0(*(int*)(s + 8), D_007CE6E8, 0);
    func_002CB660(*(int*)(s + 0x24), D_007CE6F0, 0);
    func_002CB5F0(s + 0x128, D_007CE708, 0);
    int* p = **(int***)(s + 0x20);
    func_00305900(s + 0x12C, CO_003058B0_00305810(p ? *p : 0));
    func_002CB580(s + 0x12C, D_007CE710, 0);
    func_002CB510(s + 0x124, D_007CE718, 0);
}
