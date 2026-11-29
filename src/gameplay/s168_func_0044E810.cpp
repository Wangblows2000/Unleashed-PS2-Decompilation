#include "common.h"
struct Q { char pad[0x8C]; u8 b8C; };
struct P { char pad[0x124]; u8 b124; char pad2[0x12C - 0x125]; Q* q; };
struct S { char pad[4]; P* p; };
extern "C" int func_0044E810(S* s) { P* p = s->p; if (p->q) { if (p->q->b8C) return 1; } if (p->b124) return 1; return 0; }
