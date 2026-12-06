#include "common.h"
class UnkVirt_004BF860 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a); };
struct M { u8 b[0x40]; };
struct Q { u8 b[16]; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct U { u8 p0[4]; s16 h4; };
extern "C" void* D_00872FA0;
extern "C" void* D_00872F58;
extern "C" void* func_004C04D0(void* p);
extern "C" char* func_001F7D20(void* p);
extern "C" char* func_000FDA10(void* p, int i);
extern "C" void func_003D7DB0(void* p, int a, M* m, void* c);
extern "C" void func_00108D70(void* p, int a, int b);
extern "C" UnkVirt_004BF860* func_001090D0(void* p, int a);
extern "C" UnkVirt_004BF860* func_00109540(void* p, int a);
extern "C" void func_002152F0(void* p, M* m);
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpCylinderShape_Construct(void* p, f32 a, f32 b, V4* c, V4* d);
extern "C" void* func_001FE690(Q*);
extern "C" void* Bitset128_ConstructWithBit(Q*, s32);
extern "C" void* func_001FEE70(void*, void*);
extern "C" void AddShapeCollision(void* p, void* a);
extern "C" void func_001FE260(void* p, void* a);
extern "C" void func_004BF860(char* s) {
    char* r = func_001F7D20(func_004C04D0(s));
    M m;
    func_003D7DB0(s + 0x1BC, *(int*)(s + 0x268), &m, s + 0xC0);
    int b = *(int*)(func_000FDA10(func_000FDA10(r, 3), 0) + 0x18);
    func_00108D70(s, *(int*)(func_000FDA10(func_000FDA10(r, 3), 0) + 0x14), b);
    func_001090D0(s, 0)->v3(D_00872FA0);
    func_002152F0(func_001090D0(s, 0), &m);
    U* u = (U*)func_00552A30(D_00872F58, 0x60, 0x26);
    u->h4 = 0x60;
    void* p = u;
    if (u) {
        V4 c(0.0f, 3.0f, 0.0f, 0.0f);
        V4 a(0.0f, 0.0f, 0.0f, 0.0f);
        p = hkpCylinderShape_Construct(u, 3.0f, 0.05f, &a, &c);
    }
    *(void**)(s + 0x27C) = p;
    Q q1;
    void* x = func_001FE690(&q1);
    Q q2;
    void* y = func_001FEE70(x, Bitset128_ConstructWithBit(&q2, 0x10));
    AddShapeCollision(s, *(void**)(s + 0x27C));
    func_00109540(s, 0)->v3(y);
    func_001FE260(func_00109540(s, 0), s + 0xC0);
}
