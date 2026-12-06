#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct S {
    s32 state;
    f32 t1;
    f32 t2;
    s32 flag;
    s32 handle;
    char pad14[0x20 - 0x14];
    char mtx[0x40];
    s32 u60;
    f32 timer;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983530[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFBD0(void* m, s32 id);
void func_002AFA30(void* m, s32 id, void* p);
s32 func_002AF780(void* mgr, s32 a, void* m, s32 b, s32 c);
CVector_ENM_NIGH func_001F9D00(void* m);
s32 func_002C5D30(s32 id, CVector_ENM_NIGH* v, s32 a, s32 b, f32 k);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983530);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void func_008E3CA0(S* s, f32 dt) {
    switch (s->state) {
    case 0:
        s->timer = 0.0f;
        if (func_002AF860(GetMgr(), s->handle)) {
            func_002AFBD0(GetMgr(), s->handle);
            s->flag = 0;
            s->handle = -1;
        }
        s->state = 1;
        break;
    case 1:
        if (s->flag != 0) s->state = 2;
        break;
    case 2:
        if (s->flag == 0) s->state = 0;
        s->timer = s->timer + 0.016666668f * dt;
        if (s->timer > s->t1) {
            CVector_ENM_NIGH t = func_001F9D00(s->mtx);
            s->u60 = func_002C5D30(0x63DAE, &t, 0, 0, 500.0f);
            s->handle = func_002AF780(GetMgr(), 0x2E, s->mtx, 0, 0);
            s->timer = 0.0f;
            s->state = 3;
        }
        break;
    case 3:
        s->timer = s->timer + 0.016666668f * dt;
        func_002AFA30(GetMgr(), s->handle, s->mtx);
        if (s->timer > s->t2) s->state = 4;
        break;
    case 4:
        if (func_002AF860(GetMgr(), s->handle)) {
            func_002AFA30(GetMgr(), s->handle, s->mtx);
        }
        break;
    }
}
