#include "common.h"
struct G { char pad[0x11B0]; int f; };
extern "C" int func_0010D340(void* p);
extern "C" void func_0067ECC8(void* d, int v, int n);
extern "C" void func_001EE3F0(void* p);
extern "C" void func_001FA490(void* p, void* q);
extern "C" char D_0087F7B0[];
extern "C" char D_007C2DE0[];
extern G* D_00872F48;
struct S { char pad[0x1E0]; int f1E0, f1E4, f1E8, f1EC; s16 h1F0, h1F2; };
extern "C" void func_001EED80(char* self) {
    if (func_0010D340(D_0087F7B0)) D_00872F48->f = 0;
    func_0067ECC8(self + 0x11B8, 0, 0x200);
    func_001EE3F0(self);
    S* s = (S*)self;
    s->h1F0 = 0;
    s->h1F2 = 0;
    s->f1E8 = 0;
    s->f1EC = 0;
    s->f1E4 = 0;
    s->f1E0 = 0;
    func_001FA490(self + 0x1A0, D_007C2DE0);
}
