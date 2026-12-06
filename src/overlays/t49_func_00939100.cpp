#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M_00939100 { f32 m[16]; };
struct O_00939100 {
    u8 pad0[0x4D0];
    M_00939100 m4D0;
    u8 pad510[0x628 - 0x510];
    s32 i628;
    u8 pad62C[4];
    CVector_ENM_DAY v630;
    CVector_ENM_DAY v640;
    u8 pad650[0x694 - 0x650];
    u32 u694;
    u8 pad698[0x6A8 - 0x698];
    s32 h[12];
    u8 pad6D8[8];
    M_00939100 mtx[12];
    f32 t[12];
    CVector_ENM_DAY vA10;
};
extern "C" void* D_00873234;
extern "C" s8 D_00873F90;
extern "C" u8 D_00948170[];
extern "C" u8 D_00948CC0[];
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 f);
extern "C" void func_00539F80(void* obj, void* dtor, void* chain);
extern "C" s32 func_002AF860(void* m, s32 h);
extern "C" void func_002AFA30(void* m, s32 h, M_00939100* mtx);
extern "C" s32 func_002AF780(void* m, s32 id, M_00939100* mtx, s32 a, s32 b);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY* v);
extern "C" f32 func_001F9300(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 s);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_001F9D00(const M_00939100* m);
extern "C" void func_001F9D70(M_00939100* m, const CVector_ENM_DAY& v);
extern "C" void func_001FA490(M_00939100* d, const M_00939100* s);
inline void* GetMgr00939100() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948CC0);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void func_00939100(O_00939100* self) {
    if (self->i628 != 0) return;
    if (self->u694 % 5 != 0) return;
    CVector_ENM_DAY d = func_008D0AE0(&self->v640, &self->v630);
    CVector_ENM_DAY n = func_001F93C0(&self->vA10);
    func_008CF260(&d, func_008CF250(n, func_001F9300(&n, &d)));
    for (s32 i = 0; i < 12; i++) {
        if (self->h[i] >= 0) {
            if (func_002AF860(GetMgr00939100(), self->h[i])) {
                u8* b = (u8*)self + (i << 6);
                M_00939100* m = (M_00939100*)(b + 0x6E0);
                func_001F9D70(m, func_008D0870(func_001F9D00(m), func_008CF250(d, self->t[i])));
                func_002AFA30(GetMgr00939100(), self->h[i], (M_00939100*)(b + 0x6E0));
                self->t[i] -= 0.01f;
                if (self->t[i] < 0.0f) self->t[i] = 0.0f;
            } else {
                self->h[i] = -1;
            }
        }
    }
    for (s32 j = 0; j < 12; j++) {
        s32 k = j << 2;
        s32* h = (s32*)((int)self + k + 0x6A8);
        if (*h < 0) {
            u8* b = (u8*)self + (j << 6);
            func_001FA490((M_00939100*)(b + 0x6E0), &self->m4D0);
            *(f32*)(k + (int)self + 0x9E0) = 1.0f;
            *h = func_002AF780(GetMgr00939100(), 0x66, (M_00939100*)(b + 0x6E0), 0, 1);
            break;
        }
    }
}
