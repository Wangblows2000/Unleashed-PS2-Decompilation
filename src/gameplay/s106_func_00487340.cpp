#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 CV;
struct M { char b[0x10]; };
extern "C" CV func_000DB420(M*, const CV&);
extern "C" CV func_000ED2F0(M*, void*);
extern "C" CV func_0016F6F0(f32, const CV&);
extern "C" CV func_0016F6D0(f32, const CV&);
struct O { char pad[0x10]; M m10; M m20; M m30; f32 f40; f32 f44; f32 f48; int f4c; };
extern "C" void func_00487340(O* self, CV* a1, CV* a2, f32 f12, f32 f13) {
    func_000DB420(&self->m20, func_000DB420((M*)self, *a1));
    func_000DB420(&self->m10, *a2);
    self->f40 = 0;
    self->f48 = f12;
    self->f44 = f13;
    func_000DB420(&self->m30, func_0016F6D0(self->f44, func_0016F6F0(self->f48, func_000ED2F0(&self->m10, self))));
    self->f4c = 0;
}
