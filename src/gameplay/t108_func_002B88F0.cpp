#include "common.h"
struct L { char b[8]; };
extern "C" u8 D_00850390[];
extern "C" void func_003173C0(void*);
extern "C" f32 func_00317400(void*);
extern "C" f32 func_00317410(void*);
extern "C" void func_002B88E0(L*, void*, const char*);
extern "C" int func_00286520(L*);
extern "C" void CSDLIB_RCPtrAbs_Construct2(L*, int);
extern "C" void* func_002864C0(L*);
extern "C" void func_00287E30(void*, f32, f32);
struct S {
    char p0[4]; f32 w; f32 h; char pC[4]; void* p10; u32 n14; char p18[4]; char* p1C; char p20[4];
    char o24[8]; u8 b2C; u8 b2D;
};
inline void dt(L* t) { *(void**)t = D_00850390; CSDLIB_RCPtrAbs_Construct2(t, 0); }
extern "C" void func_002B88F0(S* s) {
    s->b2C = s->b2D;
    if (s->p10 == 0) return;
    func_003173C0(s->o24);
    f32 x = s->w * func_00317400(s->o24) / 2.0f;
    f32 y = s->h * func_00317410(s->o24) / 2.0f;
    s->b2D = 0;
    if (x <= -s->w / 2.0f || x >= s->w / 2.0f) { x = 1.17549435e-38f; s->b2D = 1; }
    if (y <= -s->h / 2.0f || y >= s->h / 2.0f) { y = 1.17549435e-38f; s->b2D = 1; }
    L t;
    func_002B88E0(&t, s->p10, (s->n14 & 1) ? s->p1C : (char*)s + 0x15);
    if (func_00286520(&t) == 0) { dt(&t); return; }
    x += s->w / 2.0f;
    y += s->h / 2.0f;
    func_00287E30(func_002864C0(&t), x, y);
    dt(&t);
}
