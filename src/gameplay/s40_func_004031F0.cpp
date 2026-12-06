#include "common.h"
struct L { char pad[0x14]; int a; int b; char pad2[0x14]; };
extern "C" int func_000FDA10(int, int);
extern "C" void func_000FE1A0(L*, int);
extern "C" void func_000FD0C0(L*, int);
extern "C" void* func_000D6BD0(int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_CEnemyLinker { public: char pad[0xA0]; CC_CEnemyLinker(int); };
extern "C" void* func_004031F0(int x) {
    L l;
    func_000FE1A0(&l, func_000FDA10(x, 0));
    int v = 0;
    if (l.b > 0x20) v = l.a;
    void* r = new CC_CEnemyLinker(v);
    func_000FD0C0(&l, -1);
    return r;
}
