#include "common.h"
struct V { char b[16]; } __attribute__((aligned(16)));
struct W { V v; V pad; };
struct A { char pad[0x37C]; void* o; char pad2[0x10]; int r; };
extern "C" void func_00193BA0(void*);
extern "C" void func_00193B70(void*);
extern "C" int func_002A5FC0(V*);
extern "C" void func_00178820(void*, int);
extern "C" void func_00188D60(A* a) {
    V v1;
    func_00193BA0(&v1);
    W v2;
    func_00193BA0(&v2);
    func_00193B70(&v2);
    v1 = v2.v;
    a->r = func_002A5FC0(&v1);
    func_00178820(a->o, 0xD);
}
