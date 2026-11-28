#include "common.h"
extern "C" s32 func_00681890(void* a, void* b);
struct E260250 { s32 a; void* b; };
struct T260250 { char pad[8]; E260250* arr; };
struct P260250 { char pad[0x28]; s32 n; };
struct S260250 { char pad[4]; P260250* f4; char p1[0x74]; T260250* f7c; s32* f80; };
extern "C" s32 func_00260250(S260250* s, void* key) {
    P260250* p = s->f4;
    for (s32 i = 0; i < p->n; i++) {
        if (func_00681890(key, s->f7c->arr[i].b) == 0) {
            return s->f80[i];
        }
    }
    return -1;
}
