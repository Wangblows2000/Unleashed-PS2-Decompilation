#include "common.h"
extern "C" s32 func_006DA170(void* p);
struct S240AE0 { void* p; char pad[0x6C]; u32 f; };
extern "C" void func_00240AE0(S240AE0* s) {
    s->f = 0;
    if (s->p) {
        switch (func_006DA170(s->p)) {
        case 2: s->f |= 2;
        case 1: s->f |= 1; break;
        case 4: s->f |= 0x80000000; break;
        case 3: s->f |= 8; break;
        }
    }
}
