// near miss: 18/38, s-register assignment rotated (ret/v/first.i/n), arg spill order
#include "common.h"
struct Vec_002D37F0;
struct It_002D37F0 {
    Vec_002D37F0* c;
    s32 i;
    It_002D37F0(Vec_002D37F0* c_, s32 i_) : c(c_), i(i_) {}
};
struct Vec_002D37F0 { void* p0; s32 size; };
extern "C" void func_002D3890(Vec_002D37F0* v, It_002D37F0 pos, s32 n);
extern "C" It_002D37F0 func_002D37F0(Vec_002D37F0* v, It_002D37F0 first, It_002D37F0 last) {
    if (first.i == last.i) return It_002D37F0(first.c, first.i);
    s32 n = last.i - first.i;
    if (v->size - last.i != 0) func_002D3890(v, last, n);
    v->size -= n;
    return It_002D37F0(first.c, first.i);
}
