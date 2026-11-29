#include "common.h"
extern "C" void func_00517E30(void* d, void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(void* p) { func_00517E30(this, p); }
    virtual ~C_0084A2C0() {}
};
struct Q { f32 x, y, z, w; };
class UnkVirt_004D07D0 {
public:
    char pad0[0x1C];
    virtual void v0();
    virtual f32 v1();
};
extern "C" u8 D_007C2DD0[];
extern "C" void func_001FA0A0(void* p);
extern "C" void func_001FA0B0(void* p, const C_0084A2C0& v);
extern "C" Q func_00516E40(void* p);
extern "C" void func_001F9E80(void* p, const Q& q);
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" void func_001099B0(void* s, s32 a, s32 b);
extern "C" void func_004D05A0(void* s, f32 f);
extern "C" void func_004D07D0(UnkVirt_004D07D0* s) {
    char* p = (char*)s;
    func_001FA0A0(p + 0xC0);
    func_001FA0B0(p + 0xC0, C_0084A2C0(p + 0x17C));
    func_001F9E80(p + 0xC0, func_00516E40(p + 0x188));
    p[0x1E0] = 0;
    p[0x1E1] = 0;
    func_000DB420(p + 0x1F0, D_007C2DD0);
    func_001099B0(s, 1, 0);
    func_001099B0(s, 2, 0);
    func_001099B0(s, 4, 0);
    func_004D05A0(s, s->v1());
}
