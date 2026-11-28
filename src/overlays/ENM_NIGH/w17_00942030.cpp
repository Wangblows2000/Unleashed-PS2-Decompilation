/* w17: ENM_NIGH 0x00942030, 184 bytes. If the member at +0xA1C is non-negative, build a 0x40-byte stack block from the object, scale it uniformly by the argument, lazily build the cached singleton and pass it the member and the block; roles TENTATIVE. */
#include "common.h"
struct W17Q { u8 b[0x40]; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983960[];
void func_00942530(W17Q* q, u8* self);
void func_001FA090(W17Q* q, f32 x, f32 y, f32 z);
void func_002AF3C0(void* p);
void func_002AFA30(void* p, s32 a, W17Q* q);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF400(void* p, s32 f);
}
extern "C" void func_00942030(u8* self, f32 s) {
    if (*(s32*)(self + 0xA1C) >= 0) {
        W17Q q;
        func_00942530(&q, self);
        func_001FA090(&q, s, s, s);
        if (!D_00873234) {
            if (!D_00874144) {
                func_002AF3C0(D_00983290);
                func_00539F80(D_00983290, (void*)func_002AF400, D_00983960);
                D_00874144 = 1;
            }
            D_00873234 = D_00983290;
        }
        func_002AFA30(D_00873234, *(s32*)(self + 0xA1C), &q);
    }
}
