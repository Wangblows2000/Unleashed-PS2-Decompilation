#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx {
    u8 b[0x40];
    Mtx(const void* s) { func_001FA490(this, s); }
};
struct O {
    char p0[0x9DC]; s32 f9DC;
    char p1[0x9F0 - 0x9E0]; void* f9F0;
    char p2[0xCD0 - 0x9F4]; CVector_ENM_NIGH vCD0;
    char p3[0xD74 - 0xCE0]; s32 fD74;
    char p4[0xDA4 - 0xD78]; s32 fDA4;
    char p5[0xDAC - 0xDA8]; s32 fDAC;
    char p6[0xF30 - 0xDB0]; u8 mF30[0x40];
    char p7[0x1064 - 0xF70]; s32 f1064;
};
struct St {
    u8 pad0[0x80];
    s32 f80;
    u8 pad84[0x8C - 0x84];
    f32 f8C;
};
extern "C" {
extern u8 D_007C2DD0[];
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983980[];
extern u8 D_0097F5F8[];
extern u8 D_0097F610[];
void func_002AF3C0(void* obj);
void func_002AF400(void* obj, s32 flags);
void func_00539F80(void* o, void* d, void* m);
s32 func_002AF780(void* mgr, s32, void*, s32, s32);
O* func_00164070(St* st);
void func_009219E0(O* o, void* name);
void func_00921CA0(O* o, s32 mode);
void func_009211F0(O* o, void* name);
void func_0091D790(O* o, s32 a, s32 b, s32 c, f32 t, s32 d);
void func_001FA0D0(Mtx* m, f32 x, f32 y, f32 z);
void func_002F9510(void* p, O* o);
}
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
static inline void* Reg() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983980);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmCureMaster_CStateSpawn_vfunc04_ENM_NIGH(St* st) {
    O* o = func_00164070(st);
    st->f80 = 0;
    st->f8C = 1.5f;
    func_009219E0(o, D_0097F5F8);
    func_00921CA0(o, 0);
    func_008D0250(&o->vCD0, *(CVector_ENM_NIGH*)D_007C2DD0);
    o->fD74 = 0;
    func_009211F0(o, D_0097F610);
    o->fDAC = 1;
    if (o->f9DC == 0) {
        func_0091D790(o, 0x28, 0, 1, 1.0f, 0);
        o->fD74 = 1;
        st->f80 = 0;
    } else if (o->f9DC == 1) {
        Mtx m(o->mF30);
        func_001FA0D0(&m, 0.0f, 0.0f, 0.89f);
        o->f1064 = func_002AF780(Reg(), 0x45, &m, 0, 0);
        func_0091D790(o, 0x29, 0, 1, 1.0f, 0);
        o->fDA4 = 1;
        st->f80 = 10;
    } else if (o->f9DC == 2) {
        Mtx m(o->mF30);
        func_001FA0D0(&m, 0.0f, 0.0f, 0.89f);
        o->f1064 = func_002AF780(Reg(), 0x45, &m, 0, 0);
        func_0091D790(o, 0x1B, 1, 0, 0.2f, 0);
        st->f80 = 20;
    }
    if (o->f9F0) func_002F9510(o->f9F0, o);
}
