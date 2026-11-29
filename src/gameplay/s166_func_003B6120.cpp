#include "common.h"
struct S { char p[0xA41]; u8 fA41; char p2[0xC60 - 0xA42]; u8 fC60; };
extern "C" bool func_003B6120(S* s) {
    if (!s->fC60 && !s->fA41) return true;
    return false;
}
