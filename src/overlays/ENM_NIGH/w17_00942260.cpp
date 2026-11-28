/* w17: ENM_NIGH 0x00942260, 144 bytes. If the member at +0xA1C is non-negative, lazily build the cached singleton (guard byte, registered destructor), pass it the member and reset the member to -1; roles TENTATIVE. */
#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983960[];
void func_002AF3C0(void* p);
void func_002AFBD0(void* p, s32 a);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF400(void* p, s32 f);
}
extern "C" void func_00942260(u8* self) {
    if (*(s32*)(self + 0xA1C) >= 0) {
        if (!D_00873234) {
            if (!D_00874144) {
                func_002AF3C0(D_00983290);
                func_00539F80(D_00983290, (void*)func_002AF400, D_00983960);
                D_00874144 = 1;
            }
            D_00873234 = D_00983290;
        }
        func_002AFBD0(D_00873234, *(s32*)(self + 0xA1C));
        *(s32*)(self + 0xA1C) = -1;
    }
}
