#include "common.h"
struct V2 { f32 x, y; };
extern "C" void func_0028C280(V2*, int, V2*);
extern "C" f32 func_0028F7B0();
extern "C" void func_0028F760(f32*, f32*);
extern "C" V2 func_00280D40(char* p) {
    V2 v; v.y = 0.0f; v.x = 0.0f;
    func_0028C280(&v, *(int*)(p + 0xC), &v);
    v.y *= *(f32*)(p + 0x14) / func_0028F7B0();
    func_0028F760(&v.x, &v.y);
    return v;
}

