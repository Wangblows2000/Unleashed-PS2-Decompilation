#include "common.h"
extern "C" char D_007C2DD0[];
extern "C" void func_000DB420(void* d, void* s, void* p);
struct Bs { char pad[0xC]; Bs(void* s) { func_000DB420(this, s, D_007C2DD0); } };
class C_0084A2C0 : public Bs { public: C_0084A2C0(void* s) : Bs(s) {} virtual void v0(); };
extern "C" void func_0018BC80(char* self) {
    C_0084A2C0 a(self + 0x610);
    C_0084A2C0 b(self + 0x620);
}
