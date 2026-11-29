#include "common.h"
struct S002FB1B0 { s32 pad0; s32 count; s32 pad8; void* e[64]; };
extern "C" s32 func_002FB1B0(S002FB1B0* s, void* p) {
    for (s32 i = 0; i < 64; i++) {
        if (s->e[i] == p) {
            s->count--;
            s->e[i] = 0;
            return i;
        }
    }
    return -1;
}
