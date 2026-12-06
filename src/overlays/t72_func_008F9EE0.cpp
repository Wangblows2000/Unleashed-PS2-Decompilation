#include "common.h"
struct M40 { f32 m[16]; };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct Snd { u8 on; u8 pad[3]; void* impl; };
struct S_008F9EE0 {
    s32 state;
    f32 t1;
    f32 t2;
    s32 ready;
    s32 handle;
    u8 pad14[0xC];
    M40 m;
    s32 mode;
    s32 snd;
    f32 timer;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983610[];
extern Snd* D_00873264;
extern s8 D_0087414C;
extern u8 D_009832E0[];
extern u8 D_00983620[];
extern void* D_00873270;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
s32 func_002AF860(void* mgr, s32 id);
s32 func_002AFA30(void* mgr, s32 id, M40* m);
void func_002AFBD0(void* mgr, s32 id);
void func_002C5000(void* g, s32 a, s32 b, s32 c);
s32 func_002C5D30(s32 id, const V& p, s32 a, s32 b, f32 f);
void func_002C50D0(void* g, s32 id, const V& p);
V func_001F9D00(const M40& m);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983610);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
inline Snd* GetSnd() {
    if (!D_00873264) {
        if (!D_0087414C) {
            func_002C2510(D_009832E0);
            func_00539F80(D_009832E0, (void*)func_002C2570, D_00983620);
            D_0087414C = 1;
        }
        D_00873264 = (Snd*)D_009832E0;
    }
    return D_00873264;
}
extern "C" void func_008F9EE0(S_008F9EE0* s, f32 dt) {
    switch (s->state) {
    case 0:
        if (func_002AF860(GetMgr(), s->handle)) {
            func_002AFBD0(GetMgr(), s->handle);
            s->timer = 0.0f;
            s->ready = 0;
            s->handle = -1;
            if (s->snd != -1) {
                func_002C5000(D_00873270, s->snd, 0x53DAE, -1);
                s->snd = -1;
            }
        }
        s->state = 1;
        break;
    case 1:
        if (s->ready) s->state = 2;
        break;
    case 2: {
        if (s->ready == 0) s->state = 1;
        s->timer += 0.016666668f * dt;
        V p = func_001F9D00(s->m);
        switch (s->mode) {
        case 0:
            if (s->timer > s->t1) {
                s->snd = func_002C5D30(0x53DAE, p, 0, 0, 500.0f);
                s->handle = func_002AF780(GetMgr(), 0x31, &s->m, 0, 0);
                s->timer = 0.0f;
                s->state = 4;
            }
            break;
        case 1:
            if (s->timer > s->t1) {
                func_002C5D30(0x63DAE, p, 0, 0, 500.0f);
                s->handle = func_002AF780(GetMgr(), 0x30, &s->m, 0, 0);
                s->timer = 0.0f;
                s->state = 3;
            }
            break;
        }
        break;
    }
    case 3:
        if (s->snd != -1) {
            V q = func_001F9D00(s->m);
            s32 id = s->snd;
            Snd* g = GetSnd();
            if (g && g->on && g->impl) func_002C50D0(g->impl, id, q);
        }
        s->timer += 0.016666668f * dt;
        func_002AFA30(GetMgr(), s->handle, &s->m);
        if (s->timer > s->t2) s->state = 4;
        break;
    case 4:
        if (func_002AF860(GetMgr(), s->handle)) func_002AFA30(GetMgr(), s->handle, &s->m);
        break;
    }
}
