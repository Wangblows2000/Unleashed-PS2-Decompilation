#include "common.h"
struct H7U {
    u8 pad[8];
    u32 n8;
    u8 pad2[4];
    u32 lim;
};
extern "C" void func_002B8290(H7U* s, u32 a1, u32 a2);
extern "C" void func_002B8110(H7U* s, u32 a1, u32 a2) {
    func_002B8290(s, a1, a2);
    u32 n = s->n8 + a2;
    s->n8 = n;
    if (s->lim < n) {
        s->n8 = s->lim;
    }
}
