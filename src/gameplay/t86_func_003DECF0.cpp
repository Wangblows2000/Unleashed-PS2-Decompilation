#include "common.h"
struct CD_CVectorSq { char pad[8]; CD_CVectorSq(const CD_CVectorSq& o); ~CD_CVectorSq(); };
struct S3DECF0 {
    char pad0[0x2DC]; void* p2DC; char pad2E0[0x4FC - 0x2E0]; char o4FC[0x8D8 - 0x4FC];
    unsigned char b0 : 2; unsigned char f : 1; unsigned char b3 : 5;
    char pad8D9[0x8EC - 0x8D9]; s32 w8EC; char pad8F0[4]; s32 w8F4; char pad8F8[0x9A8 - 0x8F8]; s32 a9A8[30];
};
extern "C" f32 D_00871F18;
extern "C" f32 D_00871F1C;
extern "C" s32 D_00871F30;
extern "C" char D_007F48F0[]; extern "C" char D_007F48A0[]; extern "C" char D_007F4AF0[];
extern "C" void func_00681230(char*, const char*, const char*, u32);
extern "C" CD_CVectorSq func_00219E90(void*, char*, const char*);
extern "C" f32 func_00317400(CD_CVectorSq*);
extern "C" f32 func_00317410(CD_CVectorSq*);
extern "C" void func_00346050(void*, s32, s32, f32, f32);
static inline s32 lookup(S3DECF0* s, u32 idx) {
    if (idx >= 30) return D_00871F30;
    {
        s32 v = s->a9A8[idx];
        if (v < 0) v = D_00871F30;
        return v;
    }
}
extern "C" void func_003DECF0(S3DECF0* s) {
    if (s->f) {
        f32 k = 512.0f * D_00871F18;
        f32 m = D_00871F1C;
        for (u32 i = 0; i < 4; i++) {
            char buf[40];
            func_00681230(buf, D_007F48F0, D_007F48A0, i + 1);
            CD_CVectorSq t = func_00219E90(s->o4FC, buf, D_007F4AF0);
            u32 idx = i + s->w8F4;
            s32 a = s->w8EC;
            s32 v = lookup(s, idx);
            f32 x = func_00317400(&t) - k;
            func_00346050(s->p2DC, a, v, x, func_00317410(&t) - m);
        }
    }
}
