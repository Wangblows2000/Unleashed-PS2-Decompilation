#include "common.h"
extern "C" f32 D_00871DC4;
struct O { char b[8]; };
extern "C" char D_007F2A28[];
extern "C" char D_007F2A38[];
extern "C" void func_00219E90(void* o, int a, void* b, void* c);
extern "C" f32 func_00317400(void* o);
extern "C" void CVectorSq_Destruct(void* o, int a);
extern "C" f32 func_003CB270(char* self) {
    if (*(u8*)(self + 0xBFC) != 2) return 0.0f;
    O o;
    func_00219E90(&o, *(int*)(self + 0x86C), D_007F2A28, D_007F2A38);
    f32 r = func_00317400(&o) - D_00871DC4;
    CVectorSq_Destruct(&o, -1);
    return r;
}
