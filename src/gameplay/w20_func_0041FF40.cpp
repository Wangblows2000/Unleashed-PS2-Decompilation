// lookup then store at u16 index
// Names unknown.
#include "common.h"
extern "C" void* func_00420310(u32* o, int a);
extern "C" int func_00420280(u32* o, int a, u16 b);
extern "C" void func_0041FF40(u32* o, int i, int x) {
    void* v = func_00420310(o, x);
    if (func_00420280(o, 0, (u16)i)) o[(u16)i] = (u32)v;
}
