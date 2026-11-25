#include "common.h"
struct P8 { f32 a; s32 b; P8(f32 v) : a(v), b(0) {} };
struct T { u8 p0[0xCE8]; s32 unkCE8; u8 p1[4]; void* unkCF0; s32 unkCF4; };
extern "C" void func_009852C0(T* s);
extern "C" void func_009852B0(T* s, s32 v);
extern "C" s32 func_00298870(void* a, s32 b);
extern "C" void func_00298E00(void* a, s32 b, P8 c);
extern "C" void func_00298C50(void* a, s32 b, s32 c);
extern "C" void func_009851F0(T* s, f32 v) {
    P8 p(v);
    func_009852C0(s);
    if (s->unkCE8 == 0xFFE) func_009852B0(s, 0);
    s->unkCF4 = func_00298870(s->unkCF0, 5);
    func_00298E00(s->unkCF0, s->unkCF4, p);
    func_00298C50(s->unkCF0, s->unkCF4, 1);
}
