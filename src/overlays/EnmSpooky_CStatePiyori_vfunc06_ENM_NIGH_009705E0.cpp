/* t26: ENM_NIGH 0x009705E0. Stop the sound/effect handles: release the handle at +0x64 from the first manager if it is active, stop the effect id at +0x68 through the second manager and clear it, after clearing the owner flag +0xA40; roles TENTATIVE. */
#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983AA0[];
extern Mgr1* D_00873264;
extern s8 D_0087414C;
extern u8 D_009832E0[];
extern u8 D_00983AB0[];
u8* func_00164070();
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 h);
void func_002AFBD0(void* m, s32 h);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
}
inline void* GetMgr0() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983AA0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_0087414C) {
            func_002C2510(D_009832E0);
            func_00539F80(D_009832E0, (void*)func_002C2570, D_00983AB0);
            D_0087414C = 1;
        }
        D_00873264 = (Mgr1*)D_009832E0;
    }
    return D_00873264;
}
extern "C" void EnmSpooky_CStatePiyori_vfunc06_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(s32*)(o + 0xA40) = 0;
    s32 id = *(s32*)(self + 0x68);
    if (id != -1) {
        Mgr1* m = GetMgr1();
        if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
        *(s32*)(self + 0x68) = -1;
    }
    if (func_002AF860(GetMgr0(), *(s32*)(self + 0x64))) {
        func_002AFBD0(GetMgr0(), *(s32*)(self + 0x64));
    }
}
