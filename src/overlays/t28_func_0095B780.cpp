#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct E {
    u8 pad0[0x520];
    u8 m520[0xCD0 - 0x520];
    u8 mCD0[0xD5C - 0xCD0];
    s32 fD5C;
    u8 padD60[0xD9C - 0xD60];
    s32 fD9C;
    s32 fDA0;
    u8 padDA4[0xFEC - 0xDA4];
    s32 f1064;
};
struct Ctx {
    u8 pad0[0x60];
    u8 m60[0x10];
    u8 m70[0x10];
    f32 f80, f84, f88, f8C;
};
extern "C" void* D_00873234;
extern "C" s8 D_00874144;
extern "C" u8 D_00983290[];
extern "C" u8 D_009839E0[];
extern "C" u8 D_007C2DD0[];
extern "C" void func_002AF400(void*);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_00539F80(void* obj, void (*dtor)(void*), void* rec);
extern "C" s32 func_002AF860(void* inst, s32 id);
extern "C" void func_002AFCB0(void* inst, s32 id, s32 n);
extern "C" E* func_00164070(Ctx* c);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const void* b);
extern "C" void func_00921BE0(E* s, s32 n);
extern "C" CVector_ENM_NIGH func_00922820(E* s);
extern "C" CVector_ENM_NIGH func_008D2A00(const void* a, const CVector_ENM_NIGH& b);
extern "C" s32 func_00279020(E* s, const CVector_ENM_NIGH& v);
extern "C" s32 func_00921890(E* s, s32 a, s32 b, s32 c);
extern "C" void func_009218E0(E* s);
extern "C" void func_00922D30(E* s, s32 a, s32 b, s32 c);
inline void* Inst() {
    if (D_00873234 == 0) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, func_002AF400, D_009839E0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmThunderMaster_CStateAvoid_vfunc04_ENM_NIGH(Ctx* c) {
    E* s = func_00164070(c);
    c->f80 = 0.0f;
    c->f88 = 0.0f;
    c->f84 = 1.5f;
    c->f8C = 0.0f;
    func_008D0250(c->m60, s->m520);
    func_008D0250(c->m70, c->m60);
    func_008D0250(s->mCD0, D_007C2DD0);
    func_00921BE0(s, 3);
    if (func_002AF860(Inst(), s->f1064)) func_002AFCB0(Inst(), s->f1064, 1);
    s->fD9C = 0;
    s->fDA0 = 0;
    s32 r = func_00279020(s, func_008D2A00(s->m520, func_00922820(s)));
    s->fD5C += func_00921890(s, s->fD5C, r, 0x7FFF);
    func_009218E0(s);
    func_00922D30(s, 0xA33AE, 0, -1);
}
