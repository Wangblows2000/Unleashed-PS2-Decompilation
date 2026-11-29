#include "common.h"
struct E { int off; int pad; };
struct H { char pad[0x10]; E e[1]; };
extern "C" char* func_0023AAE0(u8* p, unsigned idx) {
    E* tab = ((H*)p)->e;
    unsigned n = p[1] | ((p[2] << 8) | ((p[4] << 24) | (p[3] << 16)));
    char* r = 0;
    if (idx < n) r = (char*)p + tab[idx].off;
    return r;
}
