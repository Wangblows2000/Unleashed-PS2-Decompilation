#include "common.h"
struct E002F9880 { s32 id; char pad[0x1C]; };
struct S002F9880 { char pad[0x10]; s32 n; char pad2[0x1C]; E002F9880 e[1]; };
extern "C" E002F9880* func_002F9880(S002F9880* s, s32 id) {
    for (s32 i = 0; i < s->n; i++) {
        if (s->e[i].id == id) return &s->e[i];
    }
    return 0;
}
