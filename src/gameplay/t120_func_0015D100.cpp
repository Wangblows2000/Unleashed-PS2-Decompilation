#include "common.h"
struct LEnt { const char* name; void* fn; s32 a; s32 b; };
extern "C" char D_007ACF38[];
extern "C" char D_007ACF20[];
extern "C" {
s32 func_00119080(void* L, s32 i);
s32 func_0011AB80(void* L, const char* s);
s32 func_00119AD0(void* L);
void func_0015CF90(void* L);
void func_00118F30(void* L);
void func_00116C00(void* L, const char* s, s32 n);
s32 func_0011A500(void* L, s32 i);
void func_001173B0(void* L, s32 n);
void func_00119630(void* L, s32 i, void* p);
void func_00117E60(void* L, void* f, s32 n);
void func_001181E0(void* L, s32 a, s32 b);
void func_00118070(void* L, s32 i, const char* s);
void func_00119B90(void* L, s32 i, s32 n);
void func_00119B60(void* L, s32 n);
void func_00119B80(void* L, s32 i);
void func_00119AE0(void* L, s32 top);
}
extern "C" s32 func_0015D100(void* L, const char* name, void* p, const char* base, LEnt* ta, LEnt* tb) {
    if (func_00119080(L, -1) != 0x0A000020) {
        return func_0011AB80(L, D_007ACF38);
    }
    s32 top = func_00119AD0(L);
    func_0015CF90(L);
    func_00118F30(L);
    func_00116C00(L, base, -1);
    func_00116C00(L, D_007ACF20, -1);
    if (func_0011A500(L, -3) >= 0) {
    func_001173B0(L, 1);
    func_00119630(L, -1, p);
    s32 i;
    for (i = 0; ta[i].name != 0; i++) {
        func_00116C00(L, ta[i].name, -1);
        func_00117E60(L, ta[i].fn, 0);
        func_001181E0(L, ta[i].a, ta[i].b);
        func_00118070(L, -1, ta[i].name);
        func_00119B90(L, -3, 0);
    }
    func_00119B90(L, -3, 0);
    func_00119B60(L, 1);
    for (i = 0; tb[i].name != 0; i++) {
        func_00116C00(L, tb[i].name, -1);
        func_00117E60(L, tb[i].fn, 0);
        func_001181E0(L, tb[i].a, tb[i].b);
        func_00118070(L, -1, tb[i].name);
        func_00119B90(L, -3, 0);
    }
    func_00116C00(L, name, -1);
    func_00118F30(L);
    func_00116C00(L, base, -1);
    func_0011A500(L, -2);
    func_00119B80(L, -2);
    func_00119B90(L, -3, 0);
    func_00119AE0(L, top);
    return 0;
    }
    func_00119AE0(L, top);
    return -1;
}
