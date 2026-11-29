#include "common.h"
extern "C" void func_000FD090(void* p);
extern "C" void func_000FE1A0(void* d, const void* s);
extern "C" void func_000FD0C0(void* p, int f);
struct S {
    char pad[0x18]; s32 m18; s32 m1C; char pad20[0x10];
    S(const void* p) { func_000FE1A0(this, p); }
    S(const S& o) { func_000FE1A0(this, &o); }
    ~S() { func_000FD0C0(this, -1); }
};
class W { public: virtual void v0(); virtual void v1(); virtual void v2(s32 a); };
struct E8 { s32 a; u16 h4; u16 h6; };
extern "C" E8 D_0075D590[];
extern "C" char D_007C83C8[];
extern "C" char* D_00872CE8;
extern "C" char* func_000FDA10(const void* s, int i);
extern "C" void func_000FE160(void* d, const void* s);
extern "C" s32 func_000FD720(void* p);
extern "C" void func_0025E3E0(void* p, char* s);
extern "C" void func_000DA520(void* a, void* b, void* c);
extern "C" void func_0025F130(void* p, S a, S b, s32* tab);
extern "C" void func_0025ED80(void* p, S a, s32* tab);
extern "C" void func_0024BB60(char* self, void* a1, void* a2, S* a3) {
    s32 tab[300];
    for (int i = 0; i < 300; i++) tab[i] = 1;
    for (int j = 0; j < 0xA9; j++) {
        s32 b = (D_0075D590[j].h4 & 1) != 0;
        if (b) tab[j] = -1;
    }
    func_0025E3E0(self + 0x860, D_007C83C8);
    char* v = func_000FDA10(a1, 0);
    ((W*)(self + 0x860))->v2(*(s32*)(v + 0x14));
    func_000DA520(self + 0x920, self + 0x860, a2);
    *(s32*)(self + 0x3AC) = 0;
    if (D_00872CE8) {
        S l1(func_000FDA10(D_00872CE8 + 0xCC, 9));
        if (func_000FD720(&l1) && l1.m18 > 0x20) {
            S l2(func_000FDA10(&l1, 2));
            if (func_000FD720(&l2) && l2.m18 > 0x20) {
                func_000FE160(self + 0x530, &l2);
                func_0025F130(self + 0x860, *a3, l2, tab);
                *(s32*)(self + 0x3AC) = *(s32*)(self + 0x894);
            }
        }
    }
    if (*(s32*)(self + 0x3AC) == 0) {
        func_0025ED80(self + 0x860, *a3, tab);
        *(s32*)(self + 0x3AC) = *(s32*)(self + 0x894);
    }
    s32 k = a3->m1C - 1;
    *(s32*)(self + 0x3B8) = k;
    *(s32*)(self + 0x3BC) = k;
}
