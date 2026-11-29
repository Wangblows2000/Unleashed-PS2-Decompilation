#include "common.h"
struct Mgr40B430 { u8 on; char p1[3]; void* snd; };
extern "C" Mgr40B430* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_00892020[];
extern "C" void func_002C2510(void* o);
extern "C" void func_002C2570(void* o, int f);
extern "C" void func_00539F80(void* o, void* d, void* c);
extern "C" void func_002C5000(void* s, s32 id, s32 a, s32 b);
inline Mgr40B430* getMgr() {
    if (D_00873264 == 0) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00892020);
            D_00872C2C = 1;
        }
        D_00873264 = (Mgr40B430*)D_00874A00;
    }
    return D_00873264;
}
struct Ent40B430 {
    s32 a;
    s32 b;
    void clear() {
        s32 id = b;
        if (id != -1) {
            Mgr40B430* m = getMgr();
            if (m && m->on && m->snd) func_002C5000(m->snd, id, -1, -1);
        }
        b = -1;
        a = -1;
    }
};
struct S40B430 {
    char pad0[0x328];
    Ent40B430 ent[1];
    Ent40B430* find(s32 key) {
        for (int i = 0; i < 1; i++) {
            Ent40B430* r = &ent[i];
            if (key == r->a) return r;
        }
        return 0;
    }
};
extern "C" void func_001F8120(void* self, s32 a);
extern "C" void func_0040B430(S40B430* self, s32 a) {
    func_001F8120(self, a);
    if (a == 0) {
        Ent40B430* e = self->find(self->ent[0].a);
        if (e) e->clear();
    }
}
