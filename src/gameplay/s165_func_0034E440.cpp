#include "common.h"
extern "C" s32* func_00420530(void*);
struct E0034E440 { char pad[0x5490]; };
struct S0034E440 { char pad[0x30]; E0034E440 e[1]; };
extern "C" u16 func_0034E440(S0034E440* s, s32 i) {
    return *func_00420530(&s->e[i]) - 1;
}
