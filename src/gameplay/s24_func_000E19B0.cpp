#include "common.h"
extern "C" void func_000E1400(void* p);
extern "C" int func_00324B20(int n);
extern "C" void func_000E1D60(void* p);
class UnkVirt_000E19B0 { public: char pad[0x110]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); char pad2[0x300 - 0x114]; };
struct S { UnkVirt_000E19B0 e[4]; };
struct G { char pad[0x34]; int v; };
extern "C" G* D_00872F48;
extern "C" u8 D_00872CB0;
extern "C" void func_000E19B0(char* self) {
    func_000E1400(self + 0xC04);
    for (int i = 0; i < 4; i++) ((S*)self)->e[i].v4();
    if (func_00324B20(4)) {
        if (!D_00872CB0) func_000E1D60(self);
    }
    if (D_00872F48->v) {
        if (!D_00872CB0) func_000E1D60(self);
    }
    self[0xD05] = 1;
}
