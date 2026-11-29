#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M { char b[0x40]; };
struct Q { char b[0x10]; };
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" char* func_002EDED0(char*);
extern "C" void func_00278A30(char*, f32);
extern "C" C_0084A2C0 D_007A7090;
extern "C" char D_00880F30[];
extern "C" char D_00880F90[];
extern "C" void func_00278B20(char*, char*);
extern "C" void func_00278B80(char*, char*);
extern "C" M func_001F8A30(char*);
extern "C" C_0084A2C0 func_001DA790(const M&, void*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" Q func_001F8AC0(void*, int);
extern "C" void func_00278BB0(char*, const Q&);
extern "C" void func_00279180(char*);
inline void h1(char* s) { func_000DB420(*(C_0084A2C0*)(s + 0xA90), D_007A7090); }
extern "C" void func_0037F2E0(char* s) {
    func_00278A30(s, *(f32*)(func_002EDED0(s) + 0x30));
    if (*(int*)(s + 0xC4)) *(u8*)(s + 0xB0C) = 1;
    *(int*)(s + 0xB00) = 0;
    *(int*)(s + 0xA38) = 0;
    *(int*)(s + 0xA1C) = 0;
    *(int*)(s + 0xA34) = 0;
    *(int*)(s + 0xA14) = 0;
    *(int*)(s + 0xA28) = 0;
    *(int*)(s + 0xA3C) = 0;
    *(int*)(s + 0xA34) = 0;
    *(int*)(s + 0xA48) = 0;
    h1(s);
    func_00278B20(s, s + 0x99C);
    func_00278B80(s, s + 0x9A8);
    func_000DB420(*(C_0084A2C0*)(s + 0xA50), func_001DA790(func_001F8A30(s + 0x530), D_00880F30));
    int v = (int)(10430.378f * func_0067B4B8(-*(f32*)(s + 0xA58), *(f32*)(s + 0xA50))) + 0x4000;
    *(int*)(s + 0xA4C) = v;
    func_00278BB0(s, func_001F8AC0(D_00880F90, v));
    func_00279180(s);
}
