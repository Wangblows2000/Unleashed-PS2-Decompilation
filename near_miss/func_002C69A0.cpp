// near miss: 5/8, frame 0x20 not 0x10; by-value struct stops tail call
#include "common.h"
struct P { void* p; };
extern "C" void func_00697F40(void* a, u32 b, P c);
extern "C" void func_002C69A0(void* a, void* b) {
    P p;
    p.p = b;
    func_00697F40(a, 0xA6000000, p);
}
