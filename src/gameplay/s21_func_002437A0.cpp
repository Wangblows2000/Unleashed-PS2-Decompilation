#include "common.h"
extern "C" void func_00243550(void* s);
extern "C" void func_000D7A80(void* p);
extern "C" void func_000D8410(void* p, void* v, s32 n);
extern "C" f32 D_0075D580[]; extern "C" f32 D_0075D584[]; extern "C" f32 D_0075D588[];
struct V3 { f32 x, y, z; };
struct S2437A0 { char pad[0x6C]; char o6c[0x114]; s32 f180; };
extern "C" void func_002437A0(S2437A0* s) {
    if (s->f180 == 0) {
        func_00243550(s);
    } else {
        V3 v; v.x = D_0075D580[0]; v.y = D_0075D584[0]; v.z = D_0075D588[0];
        func_000D7A80(&s->o6c);
        func_000D8410(&s->o6c, &v, 2);
    }
}
