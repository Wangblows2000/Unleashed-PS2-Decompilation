#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001FA0A0(void* d);
struct Mtx {
    u8 b[0x40];
    Mtx() { func_001FA0A0(this); }
    Mtx(const void* s) { func_001FA490(this, s); }
    Mtx& operator=(const Mtx& s) { func_001FA490(this, &s); return *this; }
};
class UnkVirt_008D5120 {
public:
    s32 f0, f4, f8, fC, f10;
    char pad[0x60 - 0x14];
    virtual void v0(); virtual void v1(); virtual void v2(Mtx* m, s32 a, f32 t);
};
class S : public UnkVirt_008D5120 {
public:
    char p0[0x70 - 0x64];
    s32 f70;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983280[];
void func_002AF3C0(void* obj);
void func_002AF400(void* obj, s32 flags);
void func_00539F80(void* o, void* d, void* m);
s32 func_002AF780(void* mgr, s32, void*, s32, s32);
void func_002AFBD0(void* mgr, s32 h);
void func_001FA090(Mtx* m, f32 x, f32 y, f32 z);
void func_008D5380(S* s, Mtx* m);
void func_008D53E0(S* s, Mtx* m);
}
extern "C" Mtx func_001FA500(const Mtx& a, const Mtx& b);
static inline void* Reg() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983280);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void CSfxNodeInfoNightmare_vfunc01_ENM_NIGH(S* s, s32 on, const void* mtx, s32 a3) {
    if (on && s->f70 == 1) {
        Mtx m(mtx);
        Mtx n;
        if (s->f8 < 0) {
            switch (s->f4) {
            case 1:
                s->fC = 0x27;
                s->f10 = 0;
                break;
            case 2:
                s->fC = 0x28;
                s->f10 = 0;
                func_001FA090(&m, 2.0f, 2.0f, 2.0f);
                func_008D5380(s, &m);
                break;
            case 3:
                if (s->fC != 0x2C && s->fC != 0x2B) s->fC = 0x2B;
                s->f10 = 0;
                func_008D53E0(s, &m);
                break;
            default:
                return;
            }
            m = func_001FA500(m, n);
            s->f8 = func_002AF780(Reg(), s->fC, &m, a3, s->f10 != 0);
        } else {
            switch (s->f4) { case 3: func_008D53E0(s, &m); break; }
            s->v2(&m, a3, 2.0f);
        }
    } else {
        if (s->f8 >= 0) func_002AFBD0(Reg(), s->f8);
        s->f8 = -1;
    }
}
