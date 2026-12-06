#include "common.h"
extern "C" char D_007CCAC0[];
struct CD_000D2760 {
    u32 w[3];
    CD_000D2760() { u32* p = w; for (u32 i = 0; i < 3; i++) p[i] = 0; }
    ~CD_000D2760();
};
typedef CD_000D2760 Str;
extern "C" Str func_00231AE0(const Str& a, const char* b);
extern "C" void func_000FEAD0(Str* d, const Str* s);
struct SVec;
extern "C" void Vector_Insert(SVec* v, Str* pos, u32 n, const Str* x);
struct SVec {
    u32 cap;
    u32 size;
    Str* data;
    void push_back(const Str& x) { Vector_Insert(this, data + size, 1, &x); }
};
struct Ent { const char* name; u32 x; };
struct Node { s32 n0; u32 f4; Ent* d8; s32 nC; u32 f10; Ent* d14; };
extern "C" void func_0029D310(Node* self, SVec* out, const Str& prefix, s32 flag) {
    Str s;
    if (flag) {
        Str t = func_00231AE0(prefix, D_007CCAC0);
        func_000FEAD0(&s, &t);
    }
    s32 i;
    for (i = 0; i < self->n0; i++) {
        out->push_back(func_00231AE0(s, self->d8[i].name));
    }
    for (i = 0; i < self->nC; i++) {
        func_0029D310(self, out, func_00231AE0(s, self->d14[i].name), 0);
    }
}
