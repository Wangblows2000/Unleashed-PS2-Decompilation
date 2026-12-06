#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_CNutsStartPoint { public: char pad[0x50C]; CC_CNutsStartPoint(); };
struct S { int a[12]; };
struct S2 { int a[5]; int f14; int b[6]; };
extern "C" void func_000FE1A0(void* d, void* s);
extern "C" void* func_000FDA10(void* o, int i);
extern "C" void func_002A3540(void* p, int a);
extern "C" void func_000FD0C0(void* p, int f);
extern CC_CNutsStartPoint* D_00872D98;
extern char* D_00872CE8;
extern "C" void func_00110290() {
    S a;
    S b;
    S2 c;
    if (D_00872D98) return;
    D_00872D98 = new CC_CNutsStartPoint();
    func_000FE1A0(&a, D_00872CE8 + 0xCC);
    func_000FE1A0(&b, func_000FDA10(&a, 5));
    func_000FE1A0(&c, func_000FDA10(&b, 4));
    func_002A3540(D_00872D98, c.f14);
    func_000FD0C0(&c, -1);
    func_000FD0C0(&b, -1);
    func_000FD0C0(&a, -1);
}
