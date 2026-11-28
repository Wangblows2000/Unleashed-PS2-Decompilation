#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct O { char p0[0x40]; u32 f40; u32 pad44; u32 f48; };
extern "C" C_0084A2C0 func_000DB420(void*, int);
extern "C" void func_003ED680(O* s, int a) {
    s->f48 = (s->f48 + 1) & 3;
    func_000DB420((char*)s + s->f48 * 16, a);
    s->f40 = s->f40 << 1;
    s->f40 = s->f40 & ~1u;
}
