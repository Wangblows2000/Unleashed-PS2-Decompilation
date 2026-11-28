#include "common.h"
struct I { char pad[0x120]; int x; };
struct H { I* i; };
struct G { H* h; };
extern "C" G* D_00872D68;
extern "C" void func_001142C0(u8* o) {
    o[0] = 0;
    o[1] = 0;
    o[2] = 0;
    o[3] = 1;
    if (D_00872D68) {
        H* h = D_00872D68->h;
        I* i = h ? h->i : 0;
        if (i) o[3] = i->x != 0;
    }
}
