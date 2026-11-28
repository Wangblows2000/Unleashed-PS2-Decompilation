#include "common.h"
struct V2 { f32 v[2]; };
struct E { s32 t; V2 a; V2 b; };
extern "C" E* func_000D6C30(E* e, const V2* b, s32 a) { e->t = a; e->a = b[0]; e->b = b[1]; return e; }
