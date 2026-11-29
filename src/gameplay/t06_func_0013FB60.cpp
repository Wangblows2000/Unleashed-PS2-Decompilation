#include "common.h"
struct R { char pad[0x18]; char* base; };
struct E { s32 u0; char* p; u32 lo; u32 hi; s32 off; };
struct O { char pad[0x24]; u32 n; E* ents; };
extern "C" void func_001576B0(R* r, char* p);
extern "C" char* func_0013FB60(O* o, R* r, s32 a, u32 skip, u32 key) {
    char* res = 0;
    u32 n = o->n;
    if (n >= skip) {
        for (u32 i = 0; i < n; i++) {
            E* e = o->ents;
            e += i;
            if (e->lo > key) continue;
            if (e->hi < key) continue;
            if (skip == 0) {
                func_001576B0(r, r->base + (a + e->off) * 8);
                res = o->ents[i].p + 0x1C;
                break;
            }
            skip--;
        }
    }
    return res;
}
