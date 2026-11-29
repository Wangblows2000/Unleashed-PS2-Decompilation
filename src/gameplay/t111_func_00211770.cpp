#include "common.h"
struct V3 { f32 x, y, z; V3& operator=(const V3& s) { x = s.x; y = s.y; z = s.z; return *this; } };
struct M;
struct W;
struct V4;
extern "C" {
char* func_00213020(void* self);
void func_001F1800(M*);
void func_001F17F0(W*);
V3* func_001F17E0(void* b, s32 i);
void func_001F17B0(V4* d, V3* s);
V3* func_001F17A0(M* m, s32 i);
void func_001F1770(V3* d, V4* s);
void func_005F38B0(char*);
void func_005F38C0(char*);
void func_0054A410(void*);
void func_0054A4D0(void*);
void func_005DAD30(void*, M*);
}
struct M { V3 r[4]; M() { func_001F1800(this); } };
struct W { char b[0x18]; W() { func_001F17F0(this); } };
struct X { M m; W w; };
struct V4 { f32 v[4]; V4(V3* s) { func_001F17B0(this, s); } };
extern "C" M func_0054B7D0(void* a, void* b);
struct G1 { char* p; G1(char* q) : p(q) { if (p) func_005F38B0(p); } ~G1() { if (p) func_005F38C0(p); } };
struct G2 {
    char* p;
    G2(char* q) : p(q) { if (q) { func_0054A410(q + 0x98); func_0054A410(*(char**)(q + 0x54) + 8); } }
    ~G2() { char* q = p; if (q) { func_0054A4D0(*(char**)(q + 0x54) + 8); func_0054A4D0(q + 0x98); } }
};
inline void copyRows(M* m, char* b) {
    V4 v0(func_001F17E0(b, 0));
    V4 v1(func_001F17E0(b, 1));
    V4 v2(func_001F17E0(b, 2));
    V4 v3(func_001F17E0(b, 3));
    func_001F1770(func_001F17A0(m, 0), &v0);
    func_001F1770(func_001F17A0(m, 1), &v1);
    func_001F1770(func_001F17A0(m, 2), &v2);
    func_001F1770(func_001F17A0(m, 3), &v3);
}
extern "C" void func_00211770(char* self) {
    char* b = func_00213020(self) + 0xA0;
    X x;
    copyRows(&x.m, b);
    x.m = func_0054B7D0(self + 0x130, self + 0x160);
    G1 g1(*(char**)(func_00213020(self) + 8));
    G2 g2(*(char**)(func_00213020(self) + 8));
    func_005DAD30(func_00213020(self), &x.m);
}
