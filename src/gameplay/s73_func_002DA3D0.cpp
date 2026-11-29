#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class B2DA3D0 { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); char p2[0x40 - 0x1C - 4]; };
struct O2DA3D0 { char p0[4]; u16 h4; char p6[0x5A]; char o60[0x10]; char o70[0x10]; char o80[0x10]; char p90[0x54]; f32 fE4; char pE8[0x18]; s32 w100; };
extern "C" void func_001F9760(void* d, void* s);
extern "C" void func_001F92E0(void* d, void* s);
extern "C" C_0084A2C0 func_000DB420(void* a, C_0084A2C0& b);
extern "C" void func_001FA1B0(void* d, void* s);
extern "C" void func_001FA410(void* d, void* s);
extern "C" void func_001FA500(void* d, void* a, void* b);
extern "C" void func_001FA490(void* d, void* s);
extern "C" void func_00214F30(s32 a, void* b);
extern "C" f32 func_001EC4E0(f32 a);
extern "C" void func_002DA3D0(O2DA3D0* t) {
    C_0084A2C0 v;
    func_001F9760(&v, t->o70);
    func_001F92E0(&v, (char*)t + 0xC0);
    {
        C_0084A2C0 r = func_000DB420(t->o70, v);
    }
    char la0[0x40];
    char l60[0x40];
    char l20[0x40];
    func_001FA1B0(l20, t->o60);
    func_001FA410(l60, t->o70);
    func_001FA500(la0, l60, l20);
    func_001FA490(t->o80, la0);
    if (t->w100) func_00214F30(t->w100, &v);
    f32 d = func_001EC4E0(((B2DA3D0*)t)->v1());
    t->fE4 = t->fE4 - d;
    if (t->fE4 <= 0.0f) t->h4 |= 1;
}
