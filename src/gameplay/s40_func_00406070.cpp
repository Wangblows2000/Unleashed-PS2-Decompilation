#include "common.h"
struct S { char pad[0x10]; int h; };
extern "C" int func_002F37E0(void*);
extern "C" void func_002F3830(void*, int*);
extern "C" int func_00406070(S* s, int key) {
    int idx = s->h;
    int i = 0;
    goto test;
body:
    if (key == func_002F37E0((char*)s + (idx << 2))) return 1;
    i++;
    idx = (idx + 1) & 3;
test:
    if (i < 4) goto body;
    func_002F3830((char*)s + (s->h << 2), &key);
    s->h = (s->h + 1) & 3;
    return 0;
}
