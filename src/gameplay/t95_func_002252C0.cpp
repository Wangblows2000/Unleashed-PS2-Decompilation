#include "common.h"
struct It { void* n; It(void* p) : n(p) {} It(const It& o) : n(o.n) {} };
struct Tree { s32 a; char hdr[4]; void* left; };
struct M4 { s32 a; void* buf; };
struct P { s32 a; M4 m4; };
struct S { Tree m0; Tree mC; Tree m18; P* p24; char p28[0xC]; void* p34; };
extern "C" void func_00201420(M4* m, void* b);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_00225B30(S* s, void* p);
extern "C" It func_00109B10(Tree* t, It f, It l);
extern "C" It func_00225E10(Tree* t, It f, It l);
extern "C" S* func_002252C0(S* s, s16 flag) {
    if (s) {
        P* p = s->p24;
        if (p) {
            if (p) {
                M4* m = &p->m4;
                if (m) {
                    if (m) {
                        if (p->m4.buf) func_00201420(m, p->m4.buf);
                    }
                }
                func_000D6BF0(p);
            }
            s->p24 = 0;
        }
        if (s->p34) {
            func_00225B30(s, s->p34);
            s->p34 = 0;
        }
        Tree* t = &s->m18;
        if (t) if (t) if (t) func_00109B10(t, It(s->m18.left), It(s->m18.hdr));
        t = &s->mC;
        if (t) if (t) if (t) func_00225E10(t, It(s->mC.left), It(s->mC.hdr));
        t = &s->m0;
        if (t) if (t) if (t) func_00109B10(t, It(s->m0.left), It(s->m0.hdr));
        if (flag > 0) func_000D6BF0(s);
    }
    return s;
}
