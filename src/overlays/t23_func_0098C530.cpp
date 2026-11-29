#include "common.h"
struct E { s32 u0; s32 u4; s32 u8; s32 uC; s32 u10; f32 x14, y18, z1C; s32 i20, i24, i28; };
struct It { E* p; It(E* q) : p(q) {} };
struct V {
    u32 u0; u32 n; E* base;
    It end() { return It(base + n); }
};
extern "C" E* func_0098C530(V* v, E* pos) {
    E* e = v->end().p;
    if ((e - pos) - 1 != 0) {
        E* s;
        E* d;
        d = pos;
        s = pos + 1;
        while (s < e) {
            *d = *s;
            s++;
            d++;
        }
    }
    v->n--;
    return pos;
}
