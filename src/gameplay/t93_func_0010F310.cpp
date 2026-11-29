#include "common.h"
extern "C" char* D_00872CE8;
extern "C" int D_0087F7D8[];
extern "C" void* func_001109E0(void* s, int k);
extern "C" void* func_000FDA10(void* p, int k);
extern "C" void func_000FE1A0(void* d, void* s);
extern "C" void func_000FD090(void* p);
extern "C" void func_000FE160(void* d, void* s);
extern "C" void func_000FD0C0(void* p, int f);
extern "C" void* func_000F0130(char* m, int k);
extern "C" void func_0010F9E0(void* s, int k, void* c, void* b, void* r);
struct R {
    char pad[0x30];
    R() { func_000FD090(this); }
    R(void* s) { func_000FE1A0(this, s); }
    ~R() { func_000FD0C0(this, -1); }
};
extern "C" void func_0010F310(void* self, int k) {
    void* r0 = func_001109E0(self, k);
    if (!r0) return;
    if (D_0087F7D8[0] && k != 8) return;
    R a(D_00872CE8 + 0xCC);
    R b(func_000FDA10(&a, 1));
    R c;
    if (k == 8) {
        func_000FE160(&c, func_000FDA10(&a, 0));
    } else {
        void* p = func_000F0130(D_00872CE8, k);
        if (!p) return;
        R t(p);
        func_000FE160(&c, func_000FDA10(&t, 0));
    }
    func_0010F9E0(self, k, &c, &b, r0);
}
