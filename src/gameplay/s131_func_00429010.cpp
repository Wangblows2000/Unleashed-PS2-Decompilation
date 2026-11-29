#include "common.h"
extern "C" void func_00517E30(void*, void*);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0(void* p) { func_00517E30(this, p); } virtual ~C_0084A2C0() {} };
class UnkVirt_00429010 { public: virtual void v0(); virtual void v1(f32); };
struct Q { f32 a, b, c, d; };
struct M { f32 m[16]; };
extern "C" f32 D_00870060;
extern "C" int func_001F8060(void*);
extern "C" void func_001F7510(int, Q*);
extern "C" void func_001FA0A0(M*);
extern "C" void func_001FA0B0(M*, C_0084A2C0*);
extern "C" void func_001F9E80(M*, Q*);
extern "C" void func_001F9F90(M*, f32);
extern "C" void func_001F9F00(M*, f32);
extern "C" void func_0035C740(void*, int, f32, f32, f32, M*);
extern "C" int func_0035CAE0(void*);
extern "C" void func_001FA490(void*, int);
extern "C" void func_00429010(char* self) {
    Q q70;
    func_001F7510(func_001F8060(self), &q70);
    M q30;
    func_001FA0A0(&q30);
    {
        C_0084A2C0 t(self + 0x178);
        func_001FA0B0(&q30, &t);
    }
    func_001F9E80(&q30, &q70);
    func_001F9F90(&q30, D_00870060 * *(f32*)(self + 0x1B0));
    func_001F9F00(&q30, D_00870060 * *(f32*)(self + 0x1AC));
    func_0035C740(self + 0x210, *(int*)(self + 0x1B4), *(f32*)(self + 0x1A4), *(f32*)(self + 0x1A8), *(f32*)(self + 0x1A0), &q30);
    if (!(*(f32*)(self + 0x1A0) < 2.0f)) *(u32*)(self + 0x22C) |= 1;
    if (*(int*)(self + 0x1B8)) *(u32*)(self + 0x22C) |= 2;
    ((UnkVirt_00429010*)(self + 0x210))->v1(0.0f);
    func_001FA490(self + 0xC0, func_0035CAE0(self + 0x210));
}
