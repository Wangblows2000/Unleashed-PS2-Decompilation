#include "common.h"
extern "C" char* func_00213020(void*);
extern "C" void func_0054A510(void*, int);
extern "C" void func_005F38B0(void*);
extern "C" void func_005F38C0(void*);
extern "C" void func_0054A410(void*);
extern "C" void func_0054A4D0(void*);
extern "C" void hkpAllCdPointCollector_Construct2(void*);
extern "C" void func_00211530(void*, int);
extern "C" void func_0020F630(void*, void*, void*);
extern "C" void func_001FDD40(void*, int);
extern "C" void hkpCdPointCollector_Construct3(void*, int);
extern "C" u8 D_008501B0[];
struct G1 { char* p; G1(char* q) : p(q) { if (q) func_005F38B0(q); } ~G1() { if (p) func_005F38C0(p); } };
struct G2 { char* p; G2(char* q) : p(q) { if (q) { func_0054A410(q + 0x98); func_0054A410(*(char**)(q + 0x54) + 8); } }
    ~G2() { char* q = p; if (q) { func_0054A4D0(*(char**)(q + 0x54) + 8); func_0054A4D0(q + 0x98); } } };
class W { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
 virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(void*, int); };
struct Loc { void* vp; char pad0[0x19C]; char* owner; char pad1[0xC]; char m[0x190]; int x; char pad2[0x14]; Loc() { hkpAllCdPointCollector_Construct2(this); } };
extern "C" void func_00212420(char* t, char* out) {
    *(int*)(out + 0x14) = 0;
    *(f32*)(out + 4) = 3.402820018375656e+38f;
    char* s0 = *(char**)(func_00213020(t) + 8);
    if (s0) func_0054A510(s0 + 0x98, 1);
    s0 = *(char**)(s0 + 0x6C);
    f32 f = *(f32*)(s0 + 4);
    f32 sum = *(f32*)(t + 0x44) + *(f32*)(t + 0x48);
    *(f32*)(s0 + 4) = sum + f;
    {
        G1 g1(*(char**)(func_00213020(t) + 8));
        G2 g2(*(char**)(func_00213020(t) + 8));
        ((W*)func_00213020(t))->v14(out, 0);
    }
    *(f32*)(s0 + 4) = f;
    Loc l;
    l.vp = D_008501B0;
    l.owner = t;
    func_00211530(l.m, 0);
    l.x = *(int*)(t + 0xBC);
    func_0020F630(t, out, &l);
    l.vp = D_008501B0;
    func_001FDD40(l.m, -1);
    hkpCdPointCollector_Construct3(&l, 0);
}
