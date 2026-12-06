#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: char pad[0xC]; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_000DB420(CVector*, CVector*);
extern "C" int func_001F8160(int);
extern "C" void func_00426180(void*, int);
extern "C" void func_00426E50(void*, f32);
extern "C" void func_00428D50(void*);
extern "C" void func_00428DE0(void*, CVector*, f32, CVector*);
extern "C" void func_00428BB0(char* self, f32 f) {
    CVector a, b;
    {
        CVector t = func_001F9D00(self + 0xC0);
        CVector u = func_000DB420(&a, &t);
    }
    if (func_001F8160(*(int*)(self + 0x1BC)) == 0) {
        func_00426180(self, 0);
        return;
    }
    func_00426E50(self, f);
    int g = (*(u32*)(self + 0x24C) & 0x10) != 0;
    if (g) func_00426180(self, 1);
    else func_00426180(self, 0);
    func_00428D50(self);
    {
        CVector t = func_001F9D00(self + 0xC0);
        CVector u = func_000DB420(&b, &t);
    }
    func_00428DE0(self, &a, f, &b);
}
