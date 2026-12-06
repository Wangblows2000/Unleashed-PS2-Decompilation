// near miss: 40/47, params a/v land in $s4/$s3 swapped vs original
#include "common.h"
struct Spec { char pad[0x38]; u16 flags; };
extern "C" s32 func_002D4230(Spec*, s32, char*);
extern "C" void func_002D3ED0(void*, s64, Spec*, void*, char*, s32, char*, s32);
extern "C" void func_002D3E10(void* a, s32 v, Spec* s, void* d, s32 pfx) {
    char buf[0x40];
    s32 n = 0;
    char* p = buf + 0x10;
    if (!pfx || (u16)(s->flags & 0x200)) {
        *p++ = '0';
        n++;
    }
    if (pfx) n += func_002D4230(s, pfx, p);
    func_002D3ED0(a, v, s, d, buf + 0x3F, 0, buf + 0x10, n);
}
