#include "common.h"
class Cl { public: virtual void v0(); virtual void v1(); virtual int v2(); };
struct Val { int a; Cl* b; };
struct Nd { int l; int r; unsigned p; Val v; };
struct Mp { unsigned n; Nd* root; int pad; Nd* first; };
extern "C" void* func_000D6BD0(int);
extern "C" void func_0067D008(int, void*);
extern "C" void func_0067B560();
extern "C" void func_000DDCA0(Nd*, Nd*);
extern int* D_0077F760[];
extern "C" char D_007B1ED0[];
extern "C" char D_007B1F10[];
extern "C" Nd* func_00194B80(Mp* self, Nd* par, int left, int last, Val* val) {
    if (self->n <= 0xFFFFFFFEu) {} else {
        func_0067D008(D_0077F760[0][3], D_007B1ED0);
        func_0067B560();
    }
    Nd* s1 = (Nd*)func_000D6BD0(0x14);
    if (!s1) {
        func_0067D008(D_0077F760[0][3], D_007B1F10);
        func_0067B560();
    }
    Val* s0 = &s1->v;
    if (s0) {
        s0->a = val->a;
        s0->b = val->b ? (Cl*)val->b->v2() : 0;
    }
    s1->r = 0;
    s1->l = 0;
    s1->p = (unsigned)par | (s1->p & 1);
    if (left) par->l = (int)s1; else par->r = (int)s1;
    self->n = self->n + 1;
    func_000DDCA0(s1, self->root);
    if (last) self->first = s1;
    return s1;
}
