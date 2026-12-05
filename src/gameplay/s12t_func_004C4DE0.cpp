#include "common.h"
extern "C" void func_002C2510(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C2570();
extern "C" void func_002C5000(int, int, int, int);
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
struct X { int a; int b; u8 f0:1, f1:1, f2:1, f3:1, f4:1, f5:1; char pad[3]; f32 v; };
extern "C" X* func_00693480(int);
struct G { u8 on; char pad[3]; int h; int c; };
struct Ent { int key; int val; };
struct Cont;
extern "C" void func_00327F90(Cont*, int, int, C_0084A2C0*, int, int, f32);
extern char D_00874A00[];
extern char D_00898580[];
extern G* D_00873264;
extern char D_00872C2C;

static inline G* Get() {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00898580);
            D_00872C2C = 1;
        }
        D_00873264 = (G*)D_00874A00;
    }
    return D_00873264;
}

static inline void StopSound(int h) {
    G* g = Get();
    if (g && g->on && g->h) func_002C5000(g->h, h, -1, -1);
}

struct Cont {
    Ent e[1];
    Cont() { e[0].key = -1; e[0].val = -1; }
    ~Cont() { Stop(); }
    Ent* Find(int key) {
        for (int i = 0; i < 1; i++) {
            Ent* p = &e[i];
            if (key == p->key) return p;
        }
        return 0;
    }
    void Stop() {
        Ent* p = Find(e[0].key);
        if (p) {
            if (p->val != -1) StopSound(p->val);
            p->val = -1;
            p->key = -1;
        }
    }
    void Play(X* x, C_0084A2C0* pos) {
        if (!x) return;
        if (x->f0) {
            func_00327F90(this, x->f3, x->a, pos, x->f4, x->f5, x->v);
            if (!x->f2) return;
        } else if (x->f1) {
            if (x->f2) func_00327F90(this, x->f3 + 4, x->b, pos, x->f4, x->f5, x->v);
            else func_00327F90(this, x->f3 + 2, x->b, pos, x->f4, x->f5, x->v);
            return;
        } else if (!x->f2) {
            return;
        }
        func_00327F90(this, x->f3 + 6, x->b, pos, x->f4, x->f5, x->v);
    }
};

extern "C" void func_004C4DE0(char* self, int mode) {
    C_0084A2C0 pos = func_001F9D00(self + 0xC0);
    Cont c;
    switch (mode) {
    case 0:
        break;
    case 1:
        c.Play(func_00693480(0x36), &pos);
        break;
    case 2:
        c.Play(func_00693480(0x37), &pos);
        break;
    case 3:
        c.Play(func_00693480(0x38), &pos);
        break;
    }
}
