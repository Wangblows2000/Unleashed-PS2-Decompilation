#include "common.h"
struct S { char p[0xC]; void* o; };
extern "C" int func_0051EDE0(void*);
extern "C" void func_00100DA0(S* s) {
    if (s->o) {
        if (func_0051EDE0(s->o) < 0) {
            for (;;) {
                asm { nop }
                asm { nop }
                asm { nop }
                asm { nop }
                asm { nop }
            }
        }
    }
}
