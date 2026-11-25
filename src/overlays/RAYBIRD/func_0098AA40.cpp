#include "common.h"
struct U;
struct T { u8 p0[0x994]; U* unk994; };
extern "C" void func_0098ACF0(T* s);
extern "C" void func_0098AA80(T* s);
extern "C" void func_0098AA40(T* s, U* u) {
    func_0098ACF0(s);
    s->unk994 = u;
    func_0098AA80(s);
}
