// near miss: 5/17, original range tests branch over b-return-0 blocks (bnez/bgtzl)
#include "common.h"
struct S1 { s32 v; };
struct S0 { char pad[4]; S1* p; };
extern "C" s32 func_00405960(S0* s) {
    S1* p = s->p;
    if (p) {
        s32 v = p->v;
        if (v < 2 && v > 0) {
            p->v = 3;
            return 1;
        }
    }
    return 0;
}
