#include "common.h"
struct S { char pad[0x1AC]; s32 a, b, c; f32 k; char arr[0x54]; s32 n; char pad2[0x514 - 0x214]; void* obj; };
extern "C" void __construct_array(void* p, void* c, void* d, s32 sz, s32 n);
extern "C" void NNObject_Construct();
extern "C" void NNObject_Destruct();
extern "C" void func_00508C60(S* s);
extern "C" void func_00507BD0(S* s);
extern "C" void func_00508070(S* s);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* func_001ECFA0(void* p);
extern "C" void* func_00201E80(void* m, void* q);
extern "C" void* D_00872F48;
extern "C" S* func_00506EE0(S* s) {
    s->k = 0.15f;
    __construct_array(s->arr, (void*)NNObject_Construct, (void*)NNObject_Destruct, 0x1C, 3);
    s->n = 0;
    s->a = 0;
    s->b = 0;
    s->c = 0;
    func_00508C60(s);
    func_00507BD0(s);
    func_00508070(s);
    void* m = func_000D6BD0(4);
    if (m) m = func_00201E80(m, func_001ECFA0(D_00872F48));
    s->obj = m;
    return s;
}
