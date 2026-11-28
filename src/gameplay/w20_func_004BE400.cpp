// four calls anded
// Names unknown.
#include "common.h"
extern "C" int func_000FD610(void* p);
extern "C" int func_000FD720(void* p);
extern "C" int func_004BE400(u8* o) {
    if (func_000FD610(o + 0x6F8) && func_000FD720(o + 0x6F8) && func_000FD610(o + 0x740) && func_000FD720(o + 0x740)) return 1;
    return 0;
}
