#include "common.h"
extern "C" void func_0039C9E0(void* p);
extern "C" void func_00473300();
struct S12D { char pad[0x360]; int f360; char pad2[0x370-0x364]; int f370; void* f374; };
extern "C" void func_004E21B0(S12D* s, int a) {
    if (s->f370) {
        if (s->f374) {
            s->f360 = a;
            func_0039C9E0(s->f374);
        }
    } else {
        func_00473300();
    }
}
