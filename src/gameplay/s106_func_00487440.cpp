#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 CV;
struct M { char b[0x10]; };
extern "C" CV func_000DB420(M*, const CV&);
extern "C" void func_001F92E0(M*, M*);
extern "C" void func_001F92F0(M*, M*);
struct O { char pad[0x10]; M m10; M m20; M m30; f32 f40; f32 f44; f32 f48; int f4c; };
extern "C" void func_00487440(O* self) {
    switch (self->f4c) {
    case 1:
        self->f40 = self->f40 + self->f44;
        if (self->f40 < self->f48) {
            func_001F92E0(&self->m20, &self->m30);
        } else {
            self->f40 = self->f48;
            func_000DB420(&self->m20, *(CV*)&self->m10);
            self->f4c = 4;
        }
        break;
    case 2:
        self->f40 = self->f40 - self->f44;
        if (self->f40 > 0.0f) {
            func_001F92F0(&self->m20, &self->m30);
        } else {
            self->f40 = 0.0f;
            func_000DB420(&self->m20, *(CV*)self);
            self->f4c = 0;
        }
        break;
    }
}
