// conditional load then call
// Names unknown.
#include "common.h"
extern "C" int func_00420280(u32* o, int a, u16 b);
extern "C" void func_00420330(u32* o, u32 v);
extern "C" void func_0041FFB0(u32* o, int i) {
    func_00420330(o, func_00420280(o, 0, (u16)i) ? o[(u16)i] : 0);
}
