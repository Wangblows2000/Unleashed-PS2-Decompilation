#include "common.h"
struct Slot { int f0, f4, f8, fc, f10; u8 f14; char pad[3]; int f18; u8 f1C; char pad2[0x7F]; int f9C, fA0, fA4, fA8; };
struct Pool { char pad[0x28]; Slot* arr; };
extern "C" void func_000D6700(int);
extern "C" int func_000D4EC0(Pool* p, int idx, int* out) {
    Slot* s = &p->arr[idx];
    if (s) {
        switch (s->f0) {
        case 0:
            return -4;
        case 1: case 2: case 3: case 4:
            return 0;
        case 6:
            s->f0 = 0;
            return s->f4;
        case 7:
            if (s->f14) {
                if (out) *out = s->f10; else func_000D6700(s->f10);
            }
            s->f0 = 0;
            return 1;
        }
    }
    return -4;
}
