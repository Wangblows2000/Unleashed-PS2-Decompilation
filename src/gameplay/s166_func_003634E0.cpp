#include "common.h"
struct BS { char pad[0xC]; u32 bits[1]; };
extern "C" void func_003634E0(BS* s, int i) {
    s->bits[i / 32] |= 1 << (i & 31);
}
