#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000ED2F0(char* a, void* b);
extern "C" int func_002FA060(const C_0084A2C0& t);
extern "C" C_0084A2C0 func_002FA090(void* a, int b, f32 f);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
struct S { char* p0; int p4; f32 f8; int pc; char pad[0x10]; };
extern "C" void func_002F9FC0(S* s, char* a, int b, void* c, f32 f) {
    s->p0 = a;
    s->f8 = f;
    s->pc = b;
    s->p4 = func_002FA060(func_000ED2F0(a + 0x520, c));
    func_000DB420((char*)s + 0x10, func_002FA090(c, s->p4, 2.0f));
}
