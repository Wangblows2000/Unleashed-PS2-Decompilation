#include "common.h"
struct V3 { f32 x, y, z; };
struct A70 { char pad[0x70]; };
struct A18 { char pad[0x18]; };
struct Sub { char pad[0x4C]; s32 a; s32 b; };
struct S {
    char pad0[0x88];
    A70 a[8];
    char padA[0x698 - 0x88 - 8 * 0x70];
    A18 b[5];
    char pad1[0x7A8 - 0x698 - 5 * 0x18];
    Sub* sub;
    char pad2[0x7B8 - 0x7AC];
    V3 v;
};
extern "C" void* func_00364F90();
extern "C" void func_003651B0(void*, s32, s32);
extern "C" void func_00217220(void*);
extern "C" void func_00218430(void*);
extern "C" void func_002C5C30(s32, s32, s32, s32);
extern "C" const s32 D_00814490[];
extern "C" const V3 D_00768420;
extern "C" void func_004F1200(S* s) {
    func_003651B0(func_00364F90(), 1, 10);
    for (s32 i = 0; i < 8; i++) {
        A70* p = &s->a[i];
        func_00217220(p);
        func_00218430(p);
    }
    for (s32 i = 0; i < 5; i++) {
        A18* p = &s->b[i];
        func_00217220(p);
        func_00218430(p);
    }
    Sub* q = s->sub;
    q->a = 0;
    q->b = 0;
    func_002C5C30(D_00814490[0], 0, 0, 0);
    s->v = D_00768420;
}
