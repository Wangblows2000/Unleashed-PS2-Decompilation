/* w17: ENM_NIGH 0x008D4B80, 184 bytes. Build a 0x40-byte stack block, apply a vector, lazily build the cached singleton and call it with the block; roles TENTATIVE. */
#include "common.h"
struct W17Q { u8 b[0x40]; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983280[];
void func_001FA0A0(W17Q* q);
void func_001F9D70(W17Q* q, void* v);
void func_002AF3C0(void* p);
s32 func_002AF780(void* p, s32 a, W17Q* q, s32 b, s32 c);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF400(void* p, s32 f);
}
extern "C" s32 func_008D4B80(void* unused, s32 a, s32 c, void* v) {
    W17Q q;
    func_001FA0A0(&q);
    func_001F9D70(&q, v);
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983280);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return func_002AF780(D_00873234, a, &q, 0, c);
}
