#include "common.h"
struct I { char pad[0x20]; char o[1]; };
struct H { I* i; };
struct G { H* h; };
extern "C" G* D_00872D68;
extern "C" int func_0010BB70(void*);
extern "C" int func_0016EA00() {
    if (D_00872D68) {
        H* h = D_00872D68->h;
        I* i = h ? h->i : 0;
        return func_0010BB70((char*)i + 0x20);
    }
    return 0;
}
