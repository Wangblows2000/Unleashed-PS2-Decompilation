#include "common.h"
struct Mgr412C80 { u8 on; char p1[3]; void* snd; };
extern "C" Mgr412C80* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_008920E0[];
extern "C" void func_002C2510(void* o);
extern "C" void func_002C2570(void* o, int f);
extern "C" void func_00539F80(void* o, void* d, void* c);
extern "C" void func_002C5000(void* s, s32 id, s32 a, s32 b);
inline Mgr412C80* getMgr() {
    if (D_00873264 == 0) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008920E0);
            D_00872C2C = 1;
        }
        D_00873264 = (Mgr412C80*)D_00874A00;
    }
    return D_00873264;
}
struct Ent412C80 {
    s32 a;
    s32 b;
    void clear() {
        s32 id = b;
        if (id != -1) {
            Mgr412C80* m = getMgr();
            if (m && m->on && m->snd) func_002C5000(m->snd, id, -1, -1);
        }
        b = -1;
        a = -1;
    }
};
struct S412C80 {
    char pad0[0x21A];
    u8 b21A;
    char pad21B[0x290 - 0x21B];
    Ent412C80 ent[1];
    Ent412C80* find(s32 key) {
        for (int i = 0; i < 1; i++) {
            Ent412C80* r = &ent[i];
            if (key == r->a) return r;
        }
        return 0;
    }
};
extern "C" s32 func_00412C80(S412C80* self) {
    Ent412C80* e = self->find(self->ent[0].a);
    if (e) {
        e->clear();
    }
    self->b21A = 0;
    return 1;
}
