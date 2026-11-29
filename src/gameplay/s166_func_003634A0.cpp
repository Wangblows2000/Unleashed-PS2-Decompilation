#include "common.h"
struct BS { char pad[0xC]; u32 bits[1]; };
extern "C" bool func_003634A0(BS* s, int i) {
    return (s->bits[i / 32] & (1 << (i & 31))) != 0;
}
