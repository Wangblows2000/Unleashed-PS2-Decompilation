/* w17: ENM_NIGH 0x008D58B0, 208 bytes. When the id at +8 is non-negative, release it through the lazily built cached manager and reset it to -1; make an unused matrix copy of a global; store 0x2C or 0x2B into +0xC depending on the argument and set +0x70 to 1; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct W17M {
    f32 m[16];
    W17M() {}
    W17M(const W17M& o) { func_001FA490(this, &o); }
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983280[];
extern W17M D_007C2DE0;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AFBD0(void* m, s32 a);
}
extern "C" void func_008D58B0(u8* self, s32 unused, s32 mode) {
    if (*(s32*)(self + 8) >= 0) {
        if (!D_00873234) {
            if (!D_00874144) {
                func_002AF3C0(D_00983290);
                func_00539F80(D_00983290, (void*)func_002AF400, D_00983280);
                D_00874144 = 1;
            }
            D_00873234 = D_00983290;
        }
        func_002AFBD0(D_00873234, *(s32*)(self + 8));
        *(s32*)(self + 8) = -1;
    }
    W17M m = D_007C2DE0;
    if (mode == 1) *(s32*)(self + 0xC) = 0x2C; else *(s32*)(self + 0xC) = 0x2B;
    *(s32*)(self + 0x70) = 1;
}
