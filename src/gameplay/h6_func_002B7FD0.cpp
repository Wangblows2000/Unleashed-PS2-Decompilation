#include "common.h"
struct H7U {
    u8 pad[8];
    u32 n8;
    u8 pad2[4];
    u32 lim;
};
extern "C" void func_002B8160(H7U* s);
extern "C" void func_002B7FD0(H7U* s) {
    func_002B8160(s);
    u32 n = s->n8 + 4;
    s->n8 = n;
    if (s->lim < n) {
        s->n8 = s->lim;
    }
}
