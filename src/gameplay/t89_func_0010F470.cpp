#include "common.h"
extern "C" void func_000FE1A0(void*, void*);
extern "C" void func_000FD090(void*);
extern "C" void func_000FD0C0(void*, s32);
extern "C" void func_000FE160(void*, void*);
extern "C" void* func_000FDA10(void*, s32);
struct X {
    char b[0x30];
    X(void* p) { func_000FE1A0(this, p); }
    X() { func_000FD090(this); }
    ~X() { func_000FD0C0(this, -1); }
};
struct G { char pad[0xCC]; char mCC[4]; };
extern G* D_00872CE8;
extern s32 D_0087F7C4[];
extern "C" s32 func_00110A80(void*, s32);
extern "C" void* func_000F0150(G*, s32);
extern "C" void* func_000F00F0(G*, s32);
extern "C" void func_0010F9E0(void*, s32, X*, X*, s32);
extern "C" void func_0010F470(void* o, s32 k) {
    s32 n = func_00110A80(o, k);
    if (!n) return;
    void* e = func_000F0150(D_00872CE8, k);
    if (!e) return;
    X a(e);
    X b(func_000FDA10(&a, 0));
    X c;
    if (!D_0087F7C4[0]) {
        X t(D_00872CE8->mCC);
        func_000FE160(&c, func_000FDA10(&t, 1));
    } else {
        X t(func_000F00F0(D_00872CE8, 0));
        func_000FE160(&c, func_000FDA10(&t, 2));
    }
    func_0010F9E0(o, -1, &b, &c, n);
}
