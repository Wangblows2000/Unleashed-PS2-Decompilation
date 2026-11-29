#include "common.h"
struct B_00944130 { u8 f : 1; u8 n : 7; };
struct Str_00944130 {
    u32 w0;
    u32 len;
    char* ptr;
};
extern "C" int func_00944130(Str_00944130* str, const char* s, u32 pos, u32 n) {
    u32 sz;
    const char* d;
    if (!(str->w0 & 1)) {
        d = (char*)str + 1;
        sz = ((B_00944130*)str)->n;
    } else {
        d = str->ptr;
        sz = str->len;
    }
    if (pos <= sz) {
        u32 rem = sz - pos;
        const char* p = d + pos;
        const char* e = s + n;
        goto test;
        for (;;) {
            {
                const char* q = p;
                const char* t = s;
                while (t < e) {
                    if (*t != *q) goto next;
                    t++;
                    q++;
                }
                return p - d;
            }
        next:
            p++;
            rem--;
        test:
            if (rem < n) break;
        }
    }
    return -1;
}
