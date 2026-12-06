#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class O { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int); };
struct VC { f32 x, y, z; int w; };
extern "C" char D_007F5710[];
extern int D_00872FA0;
extern void* D_00872F58;
extern f32 D_008711E0;
extern "C" int func_001F7D20(int);
extern "C" char* func_000FDA10(int, int);
extern "C" void func_00108D70(void*, int, int);
extern "C" O* func_001090D0(void*, int);
extern "C" void func_002152F0(void*, void*);
extern "C" C_0084A2C0 func_003F12F0(int);
extern "C" char* func_00552A30(void*, int, int);
extern "C" char* hkpBoxShape_Construct(char*, VC, f32);
extern "C" void func_001091E0(void*, char*);
extern "C" O* func_00109540(void*, int);
extern "C" int func_001FE690(void*);
extern "C" int func_001FE9D0(void*, int, int);
extern "C" int func_001FEE70(int, int);
extern "C" void func_001FE260(void*, void*);
extern "C" void func_003F19F0(char* t) {
    int s2 = func_001F7D20(*(int*)(D_007F5710 + *(int*)(t + 0x19C) * 20));
    int s1 = *(int*)(func_000FDA10((int)func_000FDA10(s2, 3), 0) + 0x18);
    func_00108D70(t, *(int*)(func_000FDA10((int)func_000FDA10(s2, 3), 0) + 0x14), s1);
    s1 = *(int*)(func_000FDA10((int)func_000FDA10(s2, 3), 1) + 0x18);
    func_00108D70(t, *(int*)(func_000FDA10((int)func_000FDA10(s2, 3), 1) + 0x14), s1);
    func_001090D0(t, 0)->v3(D_00872FA0);
    func_002152F0(func_001090D0(t, 0), t + 0xC0);
    func_001090D0(t, 1)->v3(D_00872FA0);
    func_002152F0(func_001090D0(t, 1), t + 0xC0);
    C_0084A2C0 v = func_003F12F0(*(int*)(t + 0x19C));
    char* p = func_00552A30(D_00872F58, 0x30, 0x26);
    *(s16*)(p + 4) = 0x30;
    if (p) {
        VC c; c.x = v.x; c.y = v.y; c.z = v.z; c.w = 0;
        p = hkpBoxShape_Construct(p, c, D_008711E0);
    }
    *(char**)(t + 0x240) = p;
    func_001091E0(t, p);
    O* o = func_00109540(t, 0);
    char b1[16], b0[16];
    int a = func_001FE690(b1);
    o->v3(func_001FEE70(a, func_001FE9D0(b0, 0x10, 0x1B)));
    func_001FE260(func_00109540(t, 0), t + 0xC0);
}
