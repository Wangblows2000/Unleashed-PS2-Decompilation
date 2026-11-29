#include "common.h"
struct T35_298E30 { char pad[0x1BC]; s32 id; u8 b; };
extern "C" u8 func_00298E30(T35_298E30* p, s32 id) {
    bool m = (p->id == id);
    if (m == 0) {
        return 0;
    }
    return p->b;
}
