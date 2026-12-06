#include "common.h"
extern const char* D_0087277C;
extern const char* D_00872778;
extern f32 D_00873960;
extern "C" char* func_00164070(void*);
extern "C" void func_0049E3D0(void*);
extern "C" void func_000DCC90(void*, const char*);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" f32* func_00164090(void*);
extern "C" void func_0049F7F0(void*, f32);
extern "C" f32 func_0016E3B0(void*);
extern "C" int func_00167510(void*, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" int func_0016E260(void*);
extern "C" void CSSonicContext_CStateFlyReflect_vfunc07(char* self) {
    int a1; f32 b1; int a2; f32 b2; char t1[16]; char t2[16];
    char* s0 = func_00164070(self);
    func_0049E3D0(s0);
    if (!*(u8*)(s0 + 0x12C0)) {
        func_000DCC90(t1, D_0087277C);
        func_0016E760(s0, t1);
        func_000D2760(t1, -1);
        return;
    }
    func_0049F7F0(s0, *func_00164090(self));
    f32 f20 = func_0016E3B0(s0);
    if (!*(u8*)(s0 + 0x12C6)) {
        f32 f0;
        if (func_00167510(*(void**)(s0 + 0x14D8), &a1, &b1, 0x158)) f0 = b1 * func_00167660(a1);
        else f0 = D_00873960;
        if (!(f20 < f0)) {
            *(u8*)(s0 + 0x12C6) = 1;
            *(u8*)(s0 + 0x12C5) = 1;
        }
    } else {
        f32 f0;
        if (func_00167510(*(void**)(s0 + 0x14D8), &a2, &b2, 0x159)) f0 = b2 * func_00167660(a2);
        else f0 = D_00873960;
        if (!(f20 < f0)) {
            *(u8*)(s0 + 0x12C5) = 0;
            *(u8*)(s0 + 0x12C6) = 0;
        }
    }
    if (func_0016E260(s0)) {
        func_000DCC90(t2, D_00872778);
        func_0016E760(s0, t2);
        func_000D2760(t2, -1);
    }
}
/* CSSonicContext_CStateFlyReflect_vfunc07 was func_004D49D0 (address 0x004D49D0); evidence: analysis/naming/names.csv */
