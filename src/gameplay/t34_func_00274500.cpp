#include "common.h"
struct S { char pad[0x35]; u8 f; };
extern "C" bool func_00274500(S* s) { bool b = s->f & 1; return b == true; }
