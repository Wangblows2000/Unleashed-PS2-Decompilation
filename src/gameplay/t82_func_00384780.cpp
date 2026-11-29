#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Q_00384780 { f32 v[16]; };
extern "C" void* func_00164070();
extern "C" int func_00680488();
extern "C" void func_0037F060(void*, int, int, int, f32);
extern "C" Q_00384780 func_001FA2C0(int);
extern "C" C_0084A2C0 func_001DA790(const Q_00384780&, const void*);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0*);
extern "C" void func_0037E600(void*, int);
static inline void asg_00384780(C_0084A2C0* d, const C_0084A2C0& s) { func_000DB420(d, &s); }
struct S_00384780 { char pad[0x5C]; s32 p5C; f32 f60; char pad2[0x70 - 0x64]; C_0084A2C0 v70; s32 p80; };
extern "C" void func_00384780(S_00384780* self) {
    char* o = (char*)func_00164070();
    self->p5C = 0;
    self->f60 = 1.0f + 3.0f * (4.656613e-10f * (f32)func_00680488());
    self->p80 = 0;
    func_0037F060(o, 10, 1, 0, 0.2f);
    asg_00384780(&self->v70, func_001DA790(func_001FA2C0((int)(182.04444885253906f * (f32)(int)(140.0f + (f32)(func_00680488() % 90)))), o + 0xA50));
    func_0037E600(o, 0);
}
