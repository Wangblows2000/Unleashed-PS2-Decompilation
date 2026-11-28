#include "common.h"
extern "C" void func_00243490(void* s, s32 a);
extern "C" void func_000D7A30(void* p);
extern "C" void func_000D8410(void* p, void* v, s32 n);
extern "C" f32 D_0075D570[]; extern "C" f32 D_0075D574[]; extern "C" f32 D_0075D578[];
struct V3 { f32 x, y, z; };
struct S243730 { char pad[0x6C]; char o6c[0x114]; s32 f180; };
extern "C" void func_00243730(S243730* s, s32 a) {
    func_00243490(s, a);
    V3 v; v.x = D_0075D570[0]; v.y = D_0075D574[0]; v.z = D_0075D578[0];
    func_000D7A30(&s->o6c);
    func_000D8410(&s->o6c, &v, 2);
    s->f180 = a;
}
