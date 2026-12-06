#include "common.h"
struct L;
extern "C" void func_000FE1A0(L* l, void* s);
extern "C" void func_000FD090(L* l);
extern "C" void func_000FD0C0(L* l, int f);
extern "C" void func_000FE160(L* l, void* s);
struct L {
    char pad[0x14]; int f14; int f18; char pad1C[0x30 - 0x1C];
    L() { func_000FD090(this); }
    L(void* s) { func_000FE1A0(this, s); }
    ~L() { func_000FD0C0(this, -1); }
};
struct FL { int* head; int count; };
struct Pool { char pad[0x44]; FL fl; };
struct S { char pad0[0x28]; int i28; void* p2C; int* p30; int i34; void* p38; void* p3C; void* p40; char pad44[0x8C - 0x44]; s16 h8C; };
struct A { char pad0[0x1C]; int i1C; };
extern "C" Pool* D_00872F58;
extern "C" void* D_00872F54;
extern "C" s8 D_00872CF4;
extern "C" char D_0087C640[];
extern "C" char D_00881060[];
extern "C" char D_00819360[];
extern "C" void func_000EDCC0();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000FDA10(A* a, int i);
extern "C" void* func_00553B80(char* s);
extern "C" int** func_0025F750(S* s, int a, int b, int c, void* d);
extern "C" void* func_00552A30(Pool* p, int a, int b);
extern "C" void* hkaAnimatedSkeleton_Construct(void* p, int a);
extern "C" int* func_00552420(Pool* p, int n);
extern "C" void func_0025F110(void* p);
extern "C" void func_0025F0F0(void* p);
extern "C" void func_0025F0E0(void* p, int v);
extern "C" void func_0025F080(void* p, int v);
extern "C" void func_0025F020(void* p, int v);
extern "C" void* func_000D6BE0(int n);
extern "C" void func_0025F540(S* s, int i, L* l, int z, int v);
extern "C" void func_00260140(S* s);
extern "C" void func_001F0DB0(void* p);
static inline void* getG() {
    if (!D_00872F54) {
        if (!D_00872CF4) { func_00539F80(D_0087C640, (void*)func_000EDCC0, D_00881060); D_00872CF4 = 1; }
        D_00872F54 = D_0087C640;
    }
    return D_00872F54;
}
extern "C" void func_0025ED80(S* self, A* a, int* tab) {
    L l(func_000FDA10(a, 0));
    int b2 = l.f18;
    int b1 = l.f14;
    self->i28 = **func_0025F750(self, b1, b2, 0, func_00553B80(D_00819360));
    void* x = func_00552A30(D_00872F58, 0x30, 0x3C);
    *(s16*)((char*)x + 4) = 0x30;
    if (x) x = hkaAnimatedSkeleton_Construct(x, self->i28);
    self->p2C = x;
    Pool* pl = D_00872F58;
    FL* f = &pl->fl;
    int* n = f->head;
    if (n) { f->count--; f->head = *(int**)f->head; }
    else n = 0;
    n = n ? n : func_00552420(pl, 4);
    if (n) {
        n[0] = self->i28;
        func_0025F110(n + 1);
        func_0025F110(n + 4);
        func_0025F0F0(n + 7);
        func_0025F0E0(n + 10, 0);
        func_0025F0E0((char*)n + 0x29, 0);
        int v = *(int*)(n[0] + 0x10);
        func_0025F080(n + 4, v);
        func_0025F080(n + 1, v);
        func_0025F020(n + 7, v);
    }
    self->p30 = n;
    self->i34 = a->i1C - 1;
    self->h8C = self->i34 + 10;
    self->p38 = func_000D6BE0(self->h8C * 4);
    self->p3C = func_000D6BE0(self->h8C * 4);
    self->p40 = func_000D6BE0(self->h8C * 4);
    L m;
    for (int i = 0; i < self->i34; i++) {
        func_000FE160(&m, func_000FDA10(a, i + 1));
        func_0025F540(self, i, &m, 0, tab[i]);
    }
    func_00260140(self);
    func_001F0DB0(getG());
}
