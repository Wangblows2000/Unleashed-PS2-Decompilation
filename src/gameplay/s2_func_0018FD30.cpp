#include "common.h"
extern "C" void func_000DB420(void* d, void* s, void* p);
struct Bs { char pad[0xC]; Bs(void* s, void* p) { func_000DB420(this, s, p); } };
class C_0084A2C0 : public Bs { public: C_0084A2C0(void* s, void* p) : Bs(s, p) {} virtual void v0(); };
extern "C" void func_0018FD30(char* self, void* a, void* b) {
    C_0084A2C0 x(a, self + 0x5D0);
    C_0084A2C0 y(b, self + 0x5E0);
}
