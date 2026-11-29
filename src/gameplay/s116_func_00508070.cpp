#include "common.h"
class UnkVirt_00508070 { public: virtual void v0(); virtual void v1(); virtual void v2(int); };
extern "C" {
struct E116 { char pad[0x14]; int a; int b; };
struct Loc116 { char b[0x28]; };
extern int D_00872CE8;
E116* func_000FDA10(void*, int);
void func_000FE1A0(void*, E116*);
void func_000FD0C0(void*, int);
void func_00508070(char* s) {
    Loc116 l;
    func_000FE1A0(&l, func_000FDA10((void*)(D_00872CE8 + 0xCC), 8));
    if (func_000FDA10(&l, 0)->b >= 0x20) ((UnkVirt_00508070*)(s + 0x1BC))->v2(func_000FDA10(&l, 0)->a);
    if (func_000FDA10(&l, 1)->b >= 0x20) ((UnkVirt_00508070*)(s + 0x1D8))->v2(func_000FDA10(&l, 1)->a);
    if (func_000FDA10(&l, 2)->b >= 0x20) ((UnkVirt_00508070*)(s + 0x1F4))->v2(func_000FDA10(&l, 2)->a);
    func_000FD0C0(&l, -1);
}
}
