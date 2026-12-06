#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
class CC_CVector_79 {
public:
    char pad[0x90];
    CC_CVector_79(int n, int f);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void func_00433F10(CC_CVector_79* p, void* q);
struct S { char pad[0xC0]; char a[0x1A4 - 0xC0]; int n; char pad2[0x260 - 0x1A8]; CC_CVector_79* p; };
extern "C" void func_00434DF0(S* s) {
    int n = s->n + 1;
    s->p = new CC_CVector_79(n, 1);
    func_00433F10(s->p, s->a);
}
