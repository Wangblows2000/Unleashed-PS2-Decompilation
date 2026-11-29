#include "common.h"
struct S { f32 f; u8 b4; u8 b5; u16 h6; }; extern "C" s32 func_003ECFE0(S* p, u16 id) { s32 r = 1; if (p->b5 == 1) { u16 h = p->h6; if (id != h) { p->f = 1.5f; p->b5 = 1; *(volatile u16*)&p->h6 = h; } else r = 0; } else r = 0; return r; }
