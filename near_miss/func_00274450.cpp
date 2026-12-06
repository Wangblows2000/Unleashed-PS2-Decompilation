// near miss: 10/21, call-result test gives beql not beqz+nop (known block)
#include "common.h"
extern "C" s32 func_003ECE50(void*);
struct S { char* p; char pad[0x31]; u8 f35; };
extern "C" s32 func_00274450(S* s, s32 flag) {
    s32 r;
    if (flag) {
        s32 b = (s->f35 & 1) != 0;
        if (b) r = 1; else r = 0;
    } else {
        if (func_003ECE50(s->p + 0x33C0)) r = 1; else r = 0;
    }
    return r;
}
