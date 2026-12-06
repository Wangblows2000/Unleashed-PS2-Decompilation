#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct F3_00922FD0 {
    f32 x, y, z;
    F3_00922FD0(const CVector_ENM_DAY& c) : x(c.x), y(c.y), z(c.z) {}
};
struct M_00922FD0 { f32 m[16]; M_00922FD0() {} };
struct Mgr1_00922FD0 { u8 on; u8 pad[3]; void* impl; };
struct O_00922FD0 {
    u8 pad0[0x4D0];
    M_00922FD0 m4D0;
    u8 pad510[0x594 - 0x510];
    void* p594;
    u8 pad598[0xC88 - 0x598];
    s32 iC88;
    u8 padC8C[0x170C - 0xC8C];
    s32 i170C;
    s32 h1710[2];
    s32 i1718[2];
    s32 t1720[2];
};
extern "C" Mgr1_00922FD0* D_00873264;
extern "C" s8 D_00873F94;
extern "C" u8 D_009481A0[];
extern "C" u8 D_00948A00[];
extern "C" u8 D_009449C0[];
extern "C" u8 D_00944A08[];
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p, s32 f);
extern "C" void func_00539F80(void* obj, void* dtor, void* chain);
extern "C" void func_002C5000(void* m, s32 id, s32 a, s32 b);
extern "C" void func_002C6030(s32 id, s32 a, const void* p, s32 h, f32 f);
extern "C" s32 func_002C5D30(s32 id, const void* p, s32 a, s32 b, f32 f);
extern "C" CVector_ENM_DAY func_001F9D00(const M_00922FD0* m);
extern "C" void func_0039CCF0(void* p, void* name, M_00922FD0* m, s32 a);
extern "C" M_00922FD0 func_001FA500(const M_00922FD0* a, const M_00922FD0* b);
inline Mgr1_00922FD0* GetMgr1_00922FD0() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948A00);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr1_00922FD0*)D_009481A0;
    }
    return D_00873264;
}
extern "C" void func_00922FD0(O_00922FD0* self) {
    s32 h = self->i170C;
    if (h >= 0) {
        if (self->iC88 == 0) {
            func_002C6030(0x132AE, 0, &func_001F9D00(&self->m4D0), self->i170C, 0.0f);
        } else {
            Mgr1_00922FD0* mg = GetMgr1_00922FD0();
            if (mg && mg->on && mg->impl) func_002C5000(mg->impl, h, -1, -1);
            self->i170C = -1;
        }
    }
    for (s32 i = 0; i < 2; i++) {
        if (self->t1720[i] > 0 || self->h1710[i] >= 0) {
            M_00922FD0 m;
            func_0039CCF0(self->p594, i == 0 ? D_009449C0 : D_00944A08, &m, 0);
            F3_00922FD0 p = func_001F9D00(&func_001FA500(&self->m4D0, &m));
            if (self->iC88 == 0) {
                u8 b = func_001F9D00(&m).y < 1.2f;
                if (b) {
                    if (self->t1720[i] > 0) {
                        if (--self->t1720[i] > 0) continue;
                        if (self->h1710[i] != -1) continue;
                        self->h1710[i] = func_002C5D30(self->i1718[i], &p, 0, 0, 0.0f);
                    } else {
                        func_002C6030(self->i1718[i], 0, &p, self->h1710[i], 0.0f);
                    }
                    continue;
                }
            }
            s32 hh = self->h1710[i];
            Mgr1_00922FD0* mg = GetMgr1_00922FD0();
            if (mg && mg->on && mg->impl) func_002C5000(mg->impl, hh, -1, -1);
            self->h1710[i] = -1;
            self->i1718[i] = -1;
            self->t1720[i] = 0;
            if (self->h1710[0] == -1 && self->h1710[1] == -1 && self->i170C < 0) {
                F3_00922FD0 q = func_001F9D00(&self->m4D0);
                self->i170C = func_002C5D30(0x132AE, &q, 0, 0, 0.0f);
            }
        }
    }
}
