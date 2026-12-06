#include "common.h"
extern "C" char D_007C2DD0[];
extern "C" void func_000DB420(void* d, void* s, void* p);
struct Bs { char pad[0xC]; Bs(void* s) { func_000DB420(this, s, D_007C2DD0); } };
class CVector : public Bs { public: CVector(void* s) : Bs(s) {} virtual void v0(); };
extern "C" void func_0018BC80(char* self) {
    CVector a(self + 0x610);
    CVector b(self + 0x620);
}
