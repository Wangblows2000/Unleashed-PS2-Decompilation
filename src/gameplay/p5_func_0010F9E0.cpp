#include "common.h"
struct V { char pad[0x18]; s32 n18; };
struct M { char pad[0x1C]; s32 n1C; };
extern "C" V* func_000FDA10(M* m, s32 i);
extern "C" void func_00112DE0(void* o, V* a, V* b, V* c, void* p, void* q);
extern "C" void func_0010F9E0(void* self, void* q, M* m, void* p, void* o) {
    s32 n = m->n1C;
    s32 i1, i2;
    for (s32 i = 0; i < n; i += 3) {
        i1 = i + 1;
        i2 = i + 2;
        if (func_000FDA10(m, i)->n18 >= 0x10) {
            V* a = func_000FDA10(m, i);
            V* b = func_000FDA10(m, i1);
            V* c = func_000FDA10(m, i2);
            func_00112DE0(o, a, b, c, p, q);
        }
    }
}
