#include "common.h"
struct Str { u32 flags; s32 len; char* ptr; };
static inline const char* data(Str* s) { return (s->flags & 1) ? s->ptr : (char*)s + 1; }
extern "C" void func_00116C00(void* p, const char* s, s32 n);
extern "C" void func_001F4620(void* p, Str* s) { func_00116C00(p, data(s), -1); }
