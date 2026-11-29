#include "common.h"
struct Rng { s32 min, max, x8; };
extern "C" Rng D_007605FC;
extern "C" Rng D_00760608;
struct Mgr {
    char pad[0x3490];
    u16 a[7];
    u16 b[7];
    u16 c[7];
    u16 d;
    u16 e;
};
extern "C" Mgr* func_00420340();
extern "C" u8 func_004204F0(Mgr* m);
extern "C" u8 func_00420500(Mgr* m);
extern "C" s32 func_00368390(void* self, s32 i, s32 k) {
    if (i < D_007605FC.min || i > D_007605FC.max) return 0;
    if (k < D_00760608.min || k > D_00760608.max) return 0;
    s32 r = 0;
    switch (k) {
    case 0: r = func_00420340()->a[i]; break;
    case 1: r = func_00420340()->b[i]; break;
    case 2: r = func_00420340()->d; break;
    case 3: r = func_00420340()->e; break;
    case 4: r = func_00420340()->c[i]; break;
    case 5: r = func_004204F0(func_00420340()); break;
    case 6: r = func_00420500(func_00420340()); break;
    }
    return r;
}
