#include "common.h"
struct T { char pad[0x60]; s32 v; };
extern "C" T* D_008733D0;
extern "C" s32 func_0037B9E0() { T* t = D_008733D0; if (t == 0) return 0; else return t->v; }
