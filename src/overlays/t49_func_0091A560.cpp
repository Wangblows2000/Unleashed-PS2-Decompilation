#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M_0091A560 { f32 m[16]; };
struct O_0091A560 {
    u8 pad0[0x4D0];
    M_0091A560 m4D0;
    u8 pad510[0x61C - 0x510];
    s32 i61C;
    u8 pad620[0x630 - 0x620];
    CVector_ENM_DAY v630;
    CVector_ENM_DAY v640;
    u8 pad650[0x694 - 0x650];
    s32 i694;
    u8 pad698[0x6A8 - 0x698];
    s32 h[32];
    u8 pad728[8];
    M_0091A560 mtx[32];
    f32 t[32];
    CVector_ENM_DAY vFB0;
};
extern "C" void* D_00873234;
extern "C" s8 D_00873F90;
extern "C" u8 D_00948170[];
extern "C" u8 D_00948970[];
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 f);
extern "C" void func_00539F80(void* obj, void* dtor, void* chain);
extern "C" s32 func_002AF860(void* m, s32 h);
struct H_0091A560 { u8 pad0[4]; void* p4; };
extern "C" H_0091A560* func_002AFD00(void* m, s32 h);
extern "C" M_0091A560 func_001FA6C0(const M_0091A560* m);
extern "C" void func_002437A0(void* p, M_0091A560* m);
extern "C" s32 func_002AF780(void* m, s32 id, M_0091A560* mtx, s32 a, s32 b);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY* v);
extern "C" f32 func_001F9300(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 s);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_001F9D00(const M_0091A560* m);
extern "C" void func_001F9D70(M_0091A560* m, const CVector_ENM_DAY& v);
extern "C" void func_001FA490(M_0091A560* d, const M_0091A560* s);
inline void* GetMgr0091A560() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948970);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void func_0091A560(O_0091A560* self) {
    if (self->i61C != 0) return;
    CVector_ENM_DAY d = func_008D0AE0(&self->v640, &self->v630);
    CVector_ENM_DAY n = func_001F93C0(&self->vFB0);
    func_008CF260(&d, func_008CF250(n, func_001F9300(&n, &d)));
    for (s32 i = 0; i < 32; i++) {
        if (self->h[i] >= 0) {
            if (func_002AF860(GetMgr0091A560(), self->h[i])) {
                M_0091A560* m = &self->mtx[i];
                func_001F9D70(m, func_008D0870(func_001F9D00(m), func_008CF250(d, self->t[i])));
                M_0091A560 x = func_001FA6C0(m);
                func_002437A0(func_002AFD00(GetMgr0091A560(), self->h[i])->p4, &x);
                self->t[i] -= 0.01f;
                if (self->t[i] < 0.0f) self->t[i] = 0.0f;
            } else {
                self->h[i] = -1;
            }
        }
    }
    if (!(self->i694 & 1)) {
        for (s32 j = 0; j < 32; j++) {
            s32 k = j << 2;
            s32* h = (s32*)((int)self + k + 0x6A8);
            if (*h < 0) {
                u8* b = (u8*)self + (j << 6);
                func_001FA490((M_0091A560*)(b + 0x730), &self->m4D0);
                *(f32*)(k + (int)self + 0xF30) = 1.0f;
                *h = func_002AF780(GetMgr0091A560(), 0x66, (M_0091A560*)(b + 0x730), 0, 1);
                break;
            }
        }
    }
}
