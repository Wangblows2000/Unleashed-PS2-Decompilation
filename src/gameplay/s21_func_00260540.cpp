#include "common.h"
extern "C" char D_007CA2A8[];
extern "C" void func_00681230(char* buf, char* fmt, s32 a, s32 b);
extern "C" s32 func_00681890(void* a, char* b);
struct E260540 { void* a; };
struct T260540 { char pad[0xC]; E260540** arr; s32 n; };
struct S260540 { char pad[0x24]; s32 f24; T260540* f28; };
extern "C" s32 func_00260540(S260540* s, s32 a) {
    if (s->f28) {
        E260540** it = s->f28->arr;
        char buf[0x40];
        func_00681230(buf, D_007CA2A8, s->f24, a);
        for (s32 i = 0; i < s->f28->n; i++, it++) {
            if (func_00681890((*it)->a, buf) == 0) return i;
        }
    }
    return -1;
}
