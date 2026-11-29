#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct SndMgr { u8 on; u8 pad[3]; void* impl; };
struct Ent { s32 p0; s32 p1; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 pad9[3]; f32 f; };
struct Pair { s32 key; s32 id; };
extern "C" {
extern SndMgr* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_00892170[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
Ent* func_00693480(s32 id);
C_0084A2C0 func_001F9D00(const void* m);
void func_00327F90(Pair* out, s32 a, s32 b, C_0084A2C0* v, s32 c, s32 d, f32 f);
}
static inline SndMgr* Mgr() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00892170);
            D_00872C2C = 1;
        }
        D_00873264 = (SndMgr*)D_00874A00;
    }
    return D_00873264;
}
static inline Pair* Find(Pair* arr, s32 key) {
    for (int i = 0; i < 1; i++) {
        if (arr[i].key == key) return &arr[i];
    }
    return 0;
}
static inline void Stop(s32 id) {
    if (id != -1) {
        SndMgr* m = Mgr();
        if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
    }
}
static inline void Release(Pair* a) {
    Pair* e = Find(a, a[0].key);
    if (e) {
        Stop(e->id);
        e->id = -1;
        e->key = -1;
    }
}
struct Handle { Pair a[1]; Handle() { a[0].key = -1; a[0].id = -1; } ~Handle() { Release(a); } };
static inline Pair* Find2(u8* s, s32 key) {
    for (int i = 0; i < 1; i++) {
        if (((Pair*)(s + i * 8 + 0x230))->key == key) return (Pair*)(s + i * 8 + 0x230);
    }
    return 0;
}
static inline void Release2(u8* s) {
    Pair* e = Find2(s, *(s32*)(s + 0x230));
    if (e) {
        Stop(e->id);
        e->id = -1;
        e->key = -1;
    }
}
extern "C" void func_00416AC0(u8* self, s32 k) {
    C_0084A2C0 v = func_001F9D00(self + 0xC0);
    switch (k) {
    case 0:
        Release2(self);
        break;
    case 1: {
        Ent* p = func_00693480(0x4F);
        if (p)
        {
            if (p->b0) {
                func_00327F90((Pair*)(self + 0x230), p->b3, p->p0, &v, p->b4, p->b5, p->f);
                if (!p->b2) goto done;
                goto six;
            } else if (p->b1) {
                if (p->b2) func_00327F90((Pair*)(self + 0x230), p->b3 + 4, p->p1, &v, p->b4, p->b5, p->f);
                else func_00327F90((Pair*)(self + 0x230), p->b3 + 2, p->p1, &v, p->b4, p->b5, p->f);
            } else if (p->b2) {
            six:
                func_00327F90((Pair*)(self + 0x230), p->b3 + 6, p->p1, &v, p->b4, p->b5, p->f);
            }
        done:;
        }
        break;
    }
    }
}
