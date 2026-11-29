#include "common.h"
class UnkVirt_0025C520 { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
struct S { int f0; int f4; UnkVirt_0025C520* f8; };
extern "C" int func_000E62E0(int, int);
extern "C" void func_000F6200(int);
extern "C" int func_000E67B0(int);
extern "C" void func_000F6280(int);
extern "C" int func_000E59B0();
extern "C" void func_000D3120(int, int);
extern "C" void func_000F6260(int);
extern "C" void func_000DED30();
extern "C" void func_0025C520(S* p) {
    if (func_000E62E0(p->f4, 0)) func_000F6200(func_000E62E0(p->f4, 0));
    bool s0 = false;
    if (func_000E62E0(p->f4, 0)) {
        if (func_000E67B0(func_000E62E0(p->f4, 0))) {
            s0 = true;
            func_000F6280(func_000E62E0(p->f4, 0));
        }
    }
    func_000D3120(func_000E59B0(), 0xB);
    if (s0) func_000F6260(func_000E62E0(p->f4, 0));
    if (p->f8) p->f8->v1();
    func_000DED30();
}
