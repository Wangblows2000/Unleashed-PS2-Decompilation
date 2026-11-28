#include "common.h"
struct H10V2 { f32 x, y; };
extern "C" H10V2 func_002815B0(void* a1);
extern "C" f32 func_00283010(u8* self) {
    H10V2 v = func_002815B0(*(void**)(self + 0x34));
    H10V2 r;
    r.x = v.x;
    r.y = v.y;
    return r.x;
}
