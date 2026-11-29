#include "common.h"
extern "C" void func_005182E0(char*, char*);
struct S { u32 cap; u32 cnt; int pad; char* ptr; };
extern "C" void func_0051CD20(S* s, char* src) {
    if (s->cnt < s->cap) {
        if (src == 0) {
            func_005182E0(s->ptr + 0x40, s->ptr);
        } else {
            func_005182E0(s->ptr + 0x40, src);
        }
        s->ptr = s->ptr + 0x40;
        s->cnt = s->cnt + 1;
    }
}
