#include "common.h"
struct O { void* f0; u8 p[0x6C]; u32 f70; };
struct B { char b[0xA0]; };
extern "C" void func_00240AE0(O* o);
extern "C" void func_0067ECC8(void* p, int v, int n);
extern "C" int func_00240C30(O* o);
extern "C" void func_006D61B0(void* a, void* b);
extern "C" void func_002410F0(O* o, void* b);
extern "C" void func_00240E10(O* o, int a);
extern "C" void func_006D6B50(void* a);
extern "C" void func_00241100(O* o);
extern "C" void func_00240A30(O* o) {
    func_00240AE0(o);
    if (o->f0) {
        int buf[0x28];
        func_0067ECC8(buf, 0, 0xA0);
        if (func_00240C30(o) == 0) func_006D61B0(o->f0, buf);
        func_002410F0(o, buf);
        if (buf[0]) {
            func_00240E10(o, buf[0]);
            func_006D6B50(o->f0);
            o->f70 |= 4;
        } else {
            o->f70 &= ~4;
        }
        func_00241100(o);
    }
}
