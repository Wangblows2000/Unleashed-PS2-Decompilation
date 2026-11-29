#include "common.h"
extern "C" s32 func_000DBC00(void* p);
struct S { char pad[0xE8]; void* o; };
extern "C" bool func_00278830(S* s, s32 a) {
    if (!s->o) return false;
    return a == func_000DBC00(s->o);
}
