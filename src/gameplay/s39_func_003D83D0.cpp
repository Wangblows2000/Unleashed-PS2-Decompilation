#include "common.h"
struct P { int p0; int f4; char p8[0x10]; int f18; };
struct Q { f32 p0; f32 f4; f32 f8; };
struct O { char p0[4]; P* f4; char p8[0x14]; f32 f1C; };
extern "C" Q* func_003D8540(O*);
extern "C" void func_0051D590(int, int, int, f32);
extern "C" void func_003D83D0(O* s, f32 t) {
    f32 a = func_003D8540(s)->f4;
    f32 b = func_003D8540(s)->f8;
    s->f1C = a + t * (b - a);
    int x = s->f4->f4;
    int y = s->f4->f18;
    func_0051D590(y, x, (int)func_003D8540(s), s->f1C);
}
