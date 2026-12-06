#include "common.h"
struct S { char p[0xC]; void* o; };
extern "C" int func_0051EDE0(void*);
extern "C" void NeParticle_Texture_vfunc03(S* s) {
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
/* NeParticle_Texture_vfunc03 was func_00100DA0 (address 0x00100DA0); evidence: analysis/naming/names.csv */
