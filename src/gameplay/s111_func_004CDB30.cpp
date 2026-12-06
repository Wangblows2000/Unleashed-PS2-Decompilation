#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class UnkVirt_004CDB30 { public: virtual void v0(); virtual void v1(f32); };
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_001F9CF0(void*);
extern "C" CVector func_0016F6D0(f32, const CVector&);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" void func_0035C2E0(void*, const CVector&, const CVector&, f32, f32, f32);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_004CDB30(char* s) {
    CVector a = func_001F9D00(s + 0xC0);
    CVector d = func_000ED300(a, func_0016F6D0(*(f32*)(s + 0x1AC), func_001F9CF0(s + 0xC0)));
    func_0035C2E0(s + 0x1F0, a, d, *(f32*)(s + 0x1A4), *(f32*)(s + 0x1A8), *(f32*)(s + 0x1A0));
    ((UnkVirt_004CDB30*)(s + 0x1F0))->v1(0.0f);
    func_001F9D70(s + 0xC0, s + 0x230);
}
