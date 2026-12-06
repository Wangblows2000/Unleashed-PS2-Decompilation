// near miss: 10/13, out-param temp at sp+0x20 not 0x30; Z temp takes 0x30
#include "common.h"
struct H { u64 a, b; };
struct Z {};
extern "C" H* func_002A6600(H* out, s32 v);
extern "C" void func_002A6590(s32 id, H* p);
static inline void call(s32 id, H* p, Z) { func_002A6590(id, p); }
extern "C" void func_002A6550(s32 id, s32 v) {
    H t;
    call(id, func_002A6600(&t, v), Z());
}
