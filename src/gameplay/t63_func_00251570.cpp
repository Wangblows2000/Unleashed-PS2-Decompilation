#include "common.h"
extern "C" void func_00253A10(void* e, int x, int key, int w);
struct E { char pad[0x10]; int key; int cnt; char p2[0x20 - 0x18]; bool empty() { return !(cnt > 0); } };
struct S { char pad[0x2BD0]; E e[16]; };
extern "C" int func_00251570(S* s, int key, int x, int w) {
    int free = -1;
    for (int i = 0; i < 16; i++) {
        if (s->e[i].empty()) {
            if (free == -1) free = i;
        } else if (s->e[i].key == key) {
            func_00253A10(&s->e[i], x, key, w);
            return 1;
        }
    }
    if (free != -1) func_00253A10(&s->e[free], x, key, w);
    return 0;
}
