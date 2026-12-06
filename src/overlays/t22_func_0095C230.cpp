#include "common.h"
struct O {
    char pad0[0xB40]; char mB40[0xD34 - 0xB40];
    s32 fD34; char pad1[0xD94 - 0xD38];
    s32 fD94; s32 fD98; s32 fD9C; s32 fDA0;
    char pad2[0xFEC - 0xDA4]; s32 fFEC;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839E0[];
O* func_00164070();
void func_002AF3C0(void* p);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF400(void* p, s32 f);
s32 func_002AF860(void* p, s32 a);
void func_002AFCB0(void* p, s32 a, s32 b);
void func_002F72F0(void* p, s32 a, O* o);
void func_00921BE0(O* o, s32 a);
}
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839E0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmThunderMaster_CStateAvoid_vfunc06_ENM_NIGH() {
    O* o = func_00164070();
    o->fD34 = 0;
    o->fD98 = 1;
    o->fD94 = 0;
    func_002F72F0(o->mB40, 0, o);
    func_00921BE0(o, 0);
    if (func_002AF860(mgr(), o->fFEC)) {
        func_002AFCB0(mgr(), o->fFEC, 0);
    }
    o->fDA0 = 1;
    o->fD9C = 1;
}
