#include "common.h"
extern "C" void func_001FA490(void*, void*);
extern "C" void func_0051D470(void* out, void* p, s32 idx, s32 v, f32 f);
extern "C" void func_001FA3D0(void* out, f32 x, f32 y, f32 z);
extern "C" void Matrix4_Multiply_InPlace(void* a, void* b);
extern "C" void func_001FA450(void* out, f32 x, f32 y, f32 z);
extern "C" void func_00516E40(void* out, void* in);
extern "C" void func_001FA1B0(void* out, void* in);
extern "C" char D_007C2DE0[];
struct V4 { f32 x, y, z, w; };
struct O3 { V4 a, b, c; };
struct M4 { char b[0x40]; } __attribute__((aligned(16)));
extern "C" void func_00407310(void* out, char* obj, s32 idx) {
    if (idx < 0) { func_001FA490(out, D_007C2DE0); return; }
    if (*(s32*)(obj + 0x10) < 0) { func_001FA490(out, D_007C2DE0); return; }
    O3 o; M4 lF0; M4 lB0; M4 l70; M4 l30; V4 l20;
    func_0051D470(&o, *(void**)(obj + 4), idx, *(s32*)(*(char**)(obj + 8) + *(s32*)(obj + 0x10) * 8), *(f32*)(obj + 0x14));
    o.a.x = o.a.x * 100.0f;
    o.a.y = o.a.y * 100.0f;
    o.a.z = o.a.z * 100.0f;
    o.a.y = o.a.y * -1.0f;
    func_001FA490(&lF0, D_007C2DE0);
    func_001FA3D0(&lB0, o.c.x, o.c.y, o.c.z);
    Matrix4_Multiply_InPlace(&lF0, &lB0);
    func_001FA450(&l70, o.a.x, o.a.y, o.a.z);
    Matrix4_Multiply_InPlace(&lF0, &l70);
    func_00516E40(&l20, &o.b);
    func_001FA1B0(&l30, &l20);
    Matrix4_Multiply_InPlace(&lF0, &l30);
    func_001FA490(out, &lF0);
}
