/* w17: ENM_NIGH 0x0095A230, 240 bytes. Clear an owner word, then query the lazily built cached manager with the member at +0x6C and, when it says so, release that member through it; roles TENTATIVE. */
#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839E0[];
u8* func_00164070();
void func_002AF3C0(void* p);
s32 func_002AF860(void* p, s32 a);
void func_002AFBD0(void* p, s32 a);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF400(void* p, s32 f);
}
extern "C" void EnmThunderMaster_CStateDamage_vfunc06_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(s32*)(o + 0xD74) = 0;
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839E0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    if (func_002AF860(D_00873234, *(s32*)(self + 0x6C))) {
        if (!D_00873234) {
            if (!D_00874144) {
                func_002AF3C0(D_00983290);
                func_00539F80(D_00983290, (void*)func_002AF400, D_009839E0);
                D_00874144 = 1;
            }
            D_00873234 = D_00983290;
        }
        func_002AFBD0(D_00873234, *(s32*)(self + 0x6C));
    }
}
