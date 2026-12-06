#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
struct SndMgr { u8 on; u8 p[3]; void* dev; };
extern SndMgr* D_00873264;
extern s8 D_00874304;
extern SndMgr D_00999A40[];
extern u8 D_00999A28[];
static inline SndMgr* Mgr() {
    if (!D_00873264) {
        if (!D_00874304) {
            func_002C2510(D_00999A40);
            __register_global_object(D_00999A40, (void*)func_002C2570, D_00999A28);
            D_00874304 = 1;
        }
        D_00873264 = D_00999A40;
    }
    return D_00873264;
}
extern "C" void func_001F9760(void*, const void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE(const CVector_BEETLE& o) { func_001F9760(this, &o); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct P { u8 p0[0x10]; CVector_BEETLE u10; };
struct O { u8 p0[0x994]; P* u994; };
struct Snd { s32 h; s32 id; s32 kind; };
extern "C" void func_002C5000(void*, s32, s32, s32);
extern "C" void func_002C50D0(void*, s32, CVector_BEETLE*);
extern "C" s32 func_002C5C30(s32 id, s32 a, s32 b, s32 c);
extern "C" s32 func_002C5D30(s32 id, const void* p, s32 a, s32 b, f32 f);
extern "C" void func_00988330(O* o, Snd* s, s32 mode, s32 keep) {
    s32 h;
    if (mode == 2 && (h = s->h) != -1) {
        SndMgr* m = Mgr();
        if (m && m->on && m->dev) func_002C5000(m->dev, h, -1, -1);
        s->h = -1;
    } else {
        CVector_BEETLE v(o->u994->u10);
        if (mode == 0 && s->h == -1) {
            if (s->kind == 1) {
                if (keep) s->h = func_002C5D30(s->id, &v, 0, 0, 500.0f);
                else func_002C5D30(s->id, &v, 0, 0, 500.0f);
            } else if (s->kind == 0) {
                if (keep) s->h = func_002C5C30(s->id, 0, 0, 0);
                else func_002C5C30(s->id, 0, 0, 0);
            }
        } else if (mode == 1) {
            s32 h = s->h;
            if (h != -1) {
                SndMgr* m = Mgr();
                if (m && m->on && m->dev) func_002C50D0(m->dev, h, &v);
            }
        }
    }
}
