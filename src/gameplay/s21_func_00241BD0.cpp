#include "common.h"
extern "C" void* func_00168CE0(void* s);
extern "C" s32 func_001D8910(void* p);
extern "C" s32 func_001D8920(void* p);
extern "C" void func_001E5890(void* p, f32 f);
struct S241BD0 { char pad[0x60]; u8 f60; };
extern "C" s32 func_00241BD0(S241BD0* s) {
    void* o = func_00168CE0(s);
    if (!func_001D8910(o)) {
        s->f60 = 0;
        return 0;
    }
    if (!func_001D8920(o)) {
        func_001E5890(o, 0.25f);
        return 0;
    }
    return 1;
}
