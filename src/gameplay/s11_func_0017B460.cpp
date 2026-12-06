#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct A { char pad[0x10]; u8* a; void* b; };
extern "C" void* func_0016C030(void* s);
extern "C" u8 func_0018F3D0(void* p);
extern "C" CVector func_0018F3E0(void* p);
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" void func_0017B460(void* self, A* a) {
    *a->a = func_0018F3D0(func_0016C030(self));
    func_000DB420(a->b, func_0018F3E0(func_0016C030(self)));
}
