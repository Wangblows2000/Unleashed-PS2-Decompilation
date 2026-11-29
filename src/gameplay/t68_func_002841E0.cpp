#include "common.h"
struct It;
extern "C" void func_000FEA60(It* it);
struct It {
    char* p;
    It(char* n) : p(n) {}
    bool operator!=(It o) const { return p != o.p; }
    It& operator++() { func_000FEA60(this); return *this; }
};
class UnkVirt_002841E0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(void* a);
};
extern "C" s32 func_00286540(void* p);
extern "C" void* func_0028C810();
extern "C" void func_0028CC20(void* p);
extern "C" void func_0028CC60(void* p);
extern "C" It func_00285A10(void* m, f32* k);
extern "C" UnkVirt_002841E0* func_002864C0(void* p);
extern "C" void func_002841E0(char* self, f32 lo, f32 hi) {
    if (*(s32*)(self + 0xC) && func_00286540(self + 0x30)) {
        func_0028CC20(func_0028C810());
        It b(0);
        It e(0);
        b = func_00285A10(self + 0x20, &lo);
        e = func_00285A10(self + 0x20, &hi);
        for (It it = b; it != e; ++it) {
            func_002864C0(it.p + 0x10)->v7(self + 0x30);
        }
        func_0028CC60(func_0028C810());
    }
}
