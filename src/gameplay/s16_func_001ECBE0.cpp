#include "common.h"
extern "C" void func_001ECC60(void* p);
extern "C" int func_0010D340(void* p);
extern "C" int func_0010D860(void* p);
extern "C" char D_0087F7B0[];
struct S { char pad[0x20]; char f20; char pad2[0x13]; int f34; int f38; };
extern "C" void func_001ECBE0(S* s) {
    func_001ECC60(s);
    s->f20 = 1;
    if (func_0010D340(D_0087F7B0)) {
        int v = func_0010D860(D_0087F7B0) ? 1 : 2;
        if (s->f34 == 0) s->f38 = v;
    } else {
        if (s->f34 == 0) s->f38 = 1;
    }
}
