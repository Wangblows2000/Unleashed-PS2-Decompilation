#include "common.h"
struct T {};
struct P8 { s32 a, b; };
class CO_001F46C0_001F4700 { public: s32 h; P8 v; CO_001F46C0_001F4700(); ~CO_001F46C0_001F4700(); };
class CO_001F5340_001F4700 { public: s32 h; P8 v; CO_001F5340_001F4700(const CO_001F46C0_001F4700& s, char* n); ~CO_001F5340_001F4700(); };
extern "C" void* D_00872F70;
extern "C" char D_00813E10[];
extern "C" void* func_001F5C00();
extern "C" void func_001F4810(void* d, const void* s);
extern "C" void func_0011AAD0(void* o, P8 p);
extern "C" s32 func_0011AD00(void* o, s32 a, s32 b, s32 c);
extern "C" s32 func_001F46B0(T t, void* o, s32 i);
inline void assign(CO_001F46C0_001F4700* d, const CO_001F5340_001F4700& s) { func_001F4810(d, &s); }
struct S {
    void* L;
    CO_001F46C0_001F4700 a;
    CO_001F46C0_001F4700 b;
    S(char* n) {
        L = D_00872F70;
        func_001F4810(&a, func_001F5C00());
        assign(&b, CO_001F5340_001F4700(a, n));
    }
    void call() {
        func_0011AAD0(L, b.v);
        func_0011AAD0(L, a.v);
        func_0011AD00(L, 1, 1, 1);
        func_001F46B0(T(), L, -1);
    }
};
extern "C" void func_004E0690(char* self) {
    if (*(s32*)(self + 0x64) == 0) return;
    S s(D_00813E10);
    s.call();
}
