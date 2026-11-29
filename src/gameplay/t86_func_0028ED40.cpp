#include "common.h"
struct Q28ED40 { char pad[8]; s32 w8; char padC[0x2C]; s32 w38; };
struct P28ED40 { char pad[8]; s32 w8; Q28ED40* pC; };
struct N28ED40 { char pad[0x7C]; u32 w7C; N28ED40* p80; P28ED40* p84; };
extern "C" void func_0028ED40(N28ED40* n);
static inline void leaf(N28ED40* n) {
    P28ED40* m = n->p84;
    m->w8 = 0;
    m->pC->w8 = 0;
    m->pC->w38 = 1;
}
static inline void l4(N28ED40* n) { n->w7C &= 0xFFEFFFFF; if (n->p80) func_0028ED40(n->p80); else leaf(n); }
static inline void l3(N28ED40* n) { n->w7C &= 0xFFEFFFFF; if (n->p80) l4(n->p80); else leaf(n); }
static inline void l2(N28ED40* n) { n->w7C &= 0xFFEFFFFF; if (n->p80) l3(n->p80); else leaf(n); }
static inline void l1(N28ED40* n) { n->w7C &= 0xFFEFFFFF; if (n->p80) l2(n->p80); else leaf(n); }
extern "C" void func_0028ED40(N28ED40* n) {
    n->w7C &= 0xFFEFFFFF;
    if (n->p80) l1(n->p80);
    else leaf(n);
}
