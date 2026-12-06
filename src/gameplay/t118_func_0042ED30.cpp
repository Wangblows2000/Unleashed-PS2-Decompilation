#include "common.h"
extern "C" {
void func_000E6290(void* p);
void func_000E6280(void* p);
void func_000E6270(void* p);
void CVector_Construct36(void* p);
void func_000E6260(void* p);
void func_000E6220(void* p);
void func_000E61D0(void* p);
void func_000E6190(void* p);
void func_000E6150(void* p);
void func_000E6110(void* p);
void func_000E6100(void* p);
void func_000E60E0(void* p);
void func_000E60D0(void* p);
void func_000E6090(void* p);
void func_000E6060(void* p);
void func_000E6010(void* p);
void func_000E5FD0(void* p);
void func_000E5FA0(void* p);
void func_00266910(void* a, const void* b);
void func_00266900(void* a, const void* b);
void func_002668F0(void* a, const void* b);
void CVector_Construct29(void* a, const void* b);
void func_00266860(void* a, const void* b);
void func_002667F0(void* a, const void* b);
void func_00266760(void* a, const void* b);
void func_002666F0(void* a, const void* b);
void func_002666B0(void* a, const void* b);
void func_00266650(void* a, const void* b);
void func_00266640(void* a, const void* b);
void func_00266620(void* a, const void* b);
void func_00266610(void* a, const void* b);
void func_002665B0(void* a, const void* b);
void func_00266560(void* a, const void* b);
void func_002664F0(void* a, const void* b);
void func_00266480(void* a, const void* b);
void func_00266450(void* a, const void* b);
void* func_00170A40();
s32* func_001E6A40(void* p);
void func_002987E0(void* p, int a, int b);
}
extern "C" u8 D_0084A2C0[];
struct M {
    s32 f0;
    char p4[0x18];
    void* vt;
    char p20[0x20];
    M() {
        func_000E6290(this);
        func_000E6280(this);
        func_000E6270(this);
        CVector_Construct36(this);
        func_000E6260(this);
        func_000E6220(this);
        func_000E61D0(this);
        func_000E6190(this);
        func_000E6150(this);
        func_000E6110(this);
        func_000E6100(this);
        func_000E60E0(this);
        func_000E60D0(this);
        func_000E6090(this);
        func_000E6060(this);
        func_000E6010(this);
        func_000E5FD0(this);
        func_000E5FA0(this);
        f0 = 0;
    }
    M(const M& o) {
        func_00266910(this, &o);
        func_00266900(this, &o);
        func_002668F0(this, &o);
        CVector_Construct29(this, &o);
        func_00266860(this, &o);
        func_002667F0(this, &o);
        func_00266760(this, &o);
        func_002666F0(this, &o);
        func_002666B0(this, &o);
        func_00266650(this, &o);
        func_00266640(this, &o);
        func_00266620(this, &o);
        func_00266610(this, &o);
        func_002665B0(this, &o);
        func_00266560(this, &o);
        func_002664F0(this, &o);
        func_00266480(this, &o);
        func_00266450(this, &o);
    }
    ~M() { vt = D_0084A2C0; }
};
struct W {
    u32 a;
    u32 b;
    char pad[8];
    M m;
    W() {}
    W(const W& o) : a(o.a), b(o.b), m(o.m) {}
};
extern "C" void func_00298800(void* p, int a, W w, f32 f);
struct G { char pad[0x6F8]; void* p6F8; };
extern G* D_00872CE8;
extern u32 D_0087F7BC[];
extern "C" void func_0042ED30(char* self) {
    void* g = func_00170A40();
    void* s1 = D_00872CE8->p6F8;
    s32* s0 = func_001E6A40(g);
    if (!s1) return;
    if (s0[0]) return;
    if (s0[1] == 0) {
        *(u8*)(self + 0xC8) = 0;
        return;
    }
    if (s0[1] == 1) {
        func_002987E0(s1, 2, 0);
        *(u8*)(self + 0xC8) = 1;
        return;
    }
    W w1;
    w1.a = D_0087F7BC[0];
    w1.b = 4;
    w1.m.f0 = s0[2];
    func_00298800(s1, 4, w1, *(f32*)(s0 + 0x1C));
    *(u8*)(self + 0xC8) = 1;
}
