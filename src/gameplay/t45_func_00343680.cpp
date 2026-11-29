#include "common.h"
struct E50 { char pad[0x50]; };
struct V { E50* data; };
struct O { char pad[0xBC]; V v; };
extern "C" u32 func_00343700(O* p);
extern "C" E50* func_00343680(O* p, u32 i) {
    if (i >= func_00343700(p)) {
        return 0;
    }
    V* v = &p->v;
    return &v->data[i];
}
