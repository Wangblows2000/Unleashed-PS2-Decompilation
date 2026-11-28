#include "common.h"
extern "C" char D_007F4B80[], D_007F4918[], D_007F4B90[];
extern "C" int func_002173B0(void*, char*);
struct O { char p0[0x4FC]; char p4FC[0x428]; int f924; u8 b928; };
extern "C" void func_003E0950(O* s) {
    if (func_002173B0(s->p4FC, D_007F4B80)) {
        if (func_002173B0(s->p4FC, D_007F4918)) {
            if (func_002173B0(s->p4FC, D_007F4B90)) {
                if (s->b928) s->f924 = s->f924 + 1;
                else s->f924 = s->f924 - 1;
            }
        }
    }
}
