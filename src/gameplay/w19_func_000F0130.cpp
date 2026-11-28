#include "common.h"
struct S { u8 pad[0x20C]; void* t[1]; };
extern "C" void* func_000F0130(S* s, s32 i) { return s->t[i] ? s->t[i] : 0; }
