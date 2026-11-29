#include "common.h"
struct E16 { int a; char pad[12]; };
struct F16 { u8 f; char pad[15]; };
extern "C" E16 D_00801660[];
extern "C" F16 D_00801664[];
extern "C" int func_002C5D30(int, int, int, int, f32);
extern "C" int func_002C5C30(int, int, int, int);
extern "C" int func_0049CC10(int a0, int i, int b) {
    int c = 0;
    if (i == 0 || i == 8) c = 1;
    int a = D_00801660[i].a;
    if (D_00801664[i].f) return func_002C5D30(a, b, c, 0, 500.0f);
    return func_002C5C30(a, c, 0, 0);
}
