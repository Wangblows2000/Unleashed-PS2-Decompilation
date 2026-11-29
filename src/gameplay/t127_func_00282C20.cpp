#include "common.h"
struct X { char pad[0x34]; void* m34; };
struct In { char pad[0xC]; s32 type; char p10[1]; };
extern "C" {
X* func_002864C0(void*);
s32 func_00281430(void*);
void func_00281380(void*, s32);
f32 func_00282EF0(X*);
void func_00282F30(X*, f32);
f32 func_00282F80(X*);
void func_00282FC0(X*, f32);
f32 func_00281490(void*);
void func_002814F0(void*, f32);
f32 func_00283010(X*);
void func_00283050(X*, f32);
f32 func_00283060(X*);
void func_00283090(X*, f32);
f32 func_002817F0(void*);
void func_0028BFA0(s32*, s32*, f32*, f32);
f32 func_0028BF40(s32, s32, f32);
void func_00281850(void*, f32);
s32 func_002816E0(void*);
void func_00281740(void*, s32*);
s32 func_00281930(void*, s32);
void func_002819A0(void*, s32, s32*);
s32 func_00281A90(void*, s32);
void func_00281B00(void*, s32, s32);
}
extern "C" void func_00282C20(X* s, In** pp) {
    In* p = *pp;
    switch (p->type) {
    case 0: func_00281380(s->m34, func_00281430(func_002864C0(p->p10)->m34)); break;
    case 1: func_00282F30(s, func_00282EF0(func_002864C0(p->p10))); break;
    case 2: func_00282FC0(s, func_00282F80(func_002864C0(p->p10))); break;
    case 3: func_002814F0(s->m34, func_00281490(func_002864C0(p->p10)->m34)); break;
    case 4: func_00283050(s, func_00283010(func_002864C0(p->p10))); break;
    case 5: func_00283090(s, func_00283060(func_002864C0(p->p10))); break;
    case 6: {
        s32 a; s32 b; f32 c;
        func_0028BFA0(&a, &b, &c, func_002817F0(func_002864C0(p->p10)->m34));
        func_00281850(s->m34, func_0028BF40(a, b, c));
        break;
    }
    case 7: { s32 v = func_002816E0(func_002864C0(p->p10)->m34); func_00281740(s->m34, &v); break; }
    case 8: { s32 v = func_00281930(func_002864C0(p->p10)->m34, 0); func_002819A0(s->m34, 0, &v); break; }
    case 9: { s32 v = func_00281930(func_002864C0(p->p10)->m34, 1); func_002819A0(s->m34, 1, &v); break; }
    case 10: { s32 v = func_00281930(func_002864C0(p->p10)->m34, 2); func_002819A0(s->m34, 2, &v); break; }
    case 11: { s32 v = func_00281930(func_002864C0(p->p10)->m34, 3); func_002819A0(s->m34, 3, &v); break; }
    case 12: func_00281B00(s->m34, 0, func_00281A90(func_002864C0(p->p10)->m34, 0)); break;
    case 13: func_00281B00(s->m34, 1, func_00281A90(func_002864C0(p->p10)->m34, 1)); break;
    case 14: func_00281B00(s->m34, 2, func_00281A90(func_002864C0(p->p10)->m34, 2)); break;
    }
}
