#include "common.h"
struct Unk164 { char pad[0x114]; void* p114; };
extern "C" Unk164* func_00164070(void*);
extern "C" s32 func_00182E50(void*);
extern "C" s32 func_00167510(void*, void*, void*, s32);
extern "C" f32 func_00167660(void*);
extern "C" f32 func_00188110(void*);
extern "C" f32 func_00184230(void*);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern s32 D_00870F30;
extern s32 D_00870F34;
extern f32 D_00872EC4;
extern "C" s32 func_001B6350(void* a) {
    Unk164* s0 = func_00164070(a);
    if (func_00182E50(s0)) {
    void* q; f32 w; f32 t;
    if (func_00167510(s0->p114, &q, &w, 0x105)) t = w * func_00167660(q);
    else t = D_00872EC4;
    if (func_00188110(s0) < t) {
        void* q2; f32 w2;
        if (func_00167510(s0->p114, &q2, &w2, 0x9C)) t = w2 * func_00167660(q2);
        else t = D_00872EC4;
        if (func_00184230(s0) < t) {
            char tmp[16];
            func_000DCC90(tmp, D_00870F30);
            func_0016E760(s0, tmp);
            func_000D2760(tmp, -1);
        } else {
            char tmp[16];
            func_000DCC90(tmp, D_00870F34);
            func_0016E760(s0, tmp);
            func_000D2760(tmp, -1);
        }
        return 1;
    }
    }
    return 0;
}
