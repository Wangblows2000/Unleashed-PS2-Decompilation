#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M { char b[64]; } __attribute__((aligned(16)));
struct Ent { f32 f[5]; };
extern "C" Ent D_007F75C0[];
extern "C" void func_001FA490(void*, void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" C_0084A2C0 func_000DB420(int, const C_0084A2C0&);
static inline void part(char* self, M* b) {
    M a;
    func_001FA490(&a, self + 0x240);
    C_0084A2C0 t = func_001F9D00(self + 0x240);
    t.y += D_007F75C0[*(int*)(self + 0x1A0)].f[0];
    func_001F9D70(&a, &t);
    func_001FA490(b, &a);
}
extern "C" int func_00414D70(char* self, char* p) {
    M b;
    part(self, &b);
    func_000DB420(*(int*)(p + 0x10), func_001F9D00(&b));
    return 1;
}
