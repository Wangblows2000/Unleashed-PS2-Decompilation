#include "common.h"
struct E000FDBD0 { char pad[0x2C]; };
struct S000FDBD0 { char pad[0x1C]; s32 n; E000FDBD0* e; };
extern "C" s32 func_000FE040(S000FDBD0* s);
extern "C" void* func_000FDBD0(S000FDBD0* s) { void* r; s32 i = func_000FE040(s); if (i >= s->n || s->e == 0) { r = s; } else { r = &s->e[i]; } return r; }
