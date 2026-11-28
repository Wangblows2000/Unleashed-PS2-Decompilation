#include "common.h"
extern "C" void func_000D74E0(f32* d, int a, int b);
extern "C" f32 func_00516E00(f32);
extern "C" f32 func_000D7490(int a, int b, f32* v) {
    func_000D74E0(v, a, b);
    return func_00516E00(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);
}
