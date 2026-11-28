#include "common.h"
extern "C" void func_001EF120(void* g);
extern "C" void func_001EDBD0(void* g, int a);
extern "C" void func_001EDFA0(void* g);
extern "C" void func_001EDF80(void* g, void* a);
extern "C" void* D_00872F48;
struct S12G { char pad[0x1A0]; int f1a0; };
struct S12H { char pad[0x10]; int f10; };
extern "C" int func_004F58D0(S12G* s, S12H* t) {
    if (t->f10 != s->f1a0) return 0;
    func_001EF120(D_00872F48);
    func_001EDBD0(D_00872F48, s->f1a0);
    func_001EDFA0(D_00872F48);
    func_001EDF80(D_00872F48, (char*)s + 0xC0);
    return 1;
}
