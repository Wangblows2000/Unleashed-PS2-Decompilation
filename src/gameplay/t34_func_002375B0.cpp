#include "common.h"
struct Str { u32 flags; s32 len; char* ptr; };
static inline const char* data(Str* s) { return (s->flags & 1) ? s->ptr : (char*)s + 1; }
extern "C" void func_00234FC0(void* p, const char* s);
struct O { char pad[8]; void* q; };
extern "C" void func_002375B0(O* o, Str* s) { func_00234FC0(o->q, data(s)); }
