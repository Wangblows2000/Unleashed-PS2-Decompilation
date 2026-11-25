#include "common.h"
extern "C" char D_0099D928[];
extern "C" char D_0099D918[];
struct T { u8 p0[0xAD8]; u8 unkAD8[4]; };
extern "C" void* func_00164120(void* p);
extern "C" s32 func_009941A0(void* a, const char* b);
inline bool eq(void* x, const char* s) { return func_009941A0(x, s) == 0; }
extern "C" bool func_009859C0(T* s) {
    void* x = func_00164120(s->unkAD8);
    return eq(x, D_0099D928) || eq(x, D_0099D918);
}
