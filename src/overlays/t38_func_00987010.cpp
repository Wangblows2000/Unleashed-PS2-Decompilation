#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_008743B4;
extern u8 D_0098DA70[];
extern u8 D_0098DA58[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_008743B4) {
            func_002C2510(D_0098DA70);
            func_00539F80(D_0098DA70, (void*)func_002C2570, D_0098DA58);
            D_008743B4 = 1;
        }
        D_00873264 = (Mgr1*)D_0098DA70;
    }
    return D_00873264;
}
inline void Stop(s32 id) {
    Mgr1* m = GetMgr1();
    if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
}
struct CVector_RAYBIRD { f32 x, y, z; virtual ~CVector_RAYBIRD() {} };
struct P { f32 x, y, z; P(const CVector_RAYBIRD& v) : x(v.x), y(v.y), z(v.z) {} };
struct S { u8 p0[0x4D0]; u8 u4D0[0xAB0 - 0x4D0]; s32 wAB0; u8 p1[0xC90 - 0xAB4]; s32 wC90; s32 wC94; s32 wC98; };
extern "C" CVector_RAYBIRD func_001F9D00(const void*);
extern "C" void func_002C6030(s32, s32, P*, s32, f32);
extern "C" void func_00987010(S* s) {
    P p = func_001F9D00(s->u4D0);
    s32 id = s->wC90;
    if (id >= 0) {
        if (s->wAB0 == 0) {
            func_002C6030(s->wC98, 0, &p, id, 0.0f);
        } else {
            Stop(id);
            s->wC90 = -1;
        }
    }
    id = s->wC94;
    if (id >= 0) {
        if (s->wAB0 == 0) {
            func_002C6030(0x220AE, 0, &p, id, 0.0f);
        } else {
            Stop(id);
            s->wC94 = -1;
        }
    }
}
