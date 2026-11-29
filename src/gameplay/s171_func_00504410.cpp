#include "common.h"
struct S504410 { char pad[0x10]; s8 name[16]; };
extern "C" bool func_00504410(S504410* s, const s8* str) {
    if (str == 0) return false;
    for (int i = 0; i < 15; i++) {
        if (s->name[i] != str[i]) return false;
        if (str[i] == 0) break;
    }
    return true;
}
