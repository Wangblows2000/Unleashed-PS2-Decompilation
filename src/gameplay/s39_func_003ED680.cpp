#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct O { char p0[0x40]; u32 f40; u32 pad44; u32 f48; };
extern "C" CVector func_000DB420(void*, int);
extern "C" void func_003ED680(O* s, int a) {
    s->f48 = (s->f48 + 1) & 3;
    func_000DB420((char*)s + s->f48 * 16, a);
    s->f40 = s->f40 << 1;
    s->f40 = s->f40 & ~1u;
}
