#include "common.h"
extern "C" s32 func_002F8490(void* s);
struct T250090 { char pad[8]; s32 f8; };
extern "C" T250090* func_0042D110();
extern "C" s32 func_002F8B30();
extern "C" s32 func_001EE000(s32 a);
extern "C" s32 D_00872F48;
struct A250090 { char pad[0x10]; s32 f10; s32 f14; };
extern "C" s32 func_00250090(void* s, A250090* a) {
    s32 r = func_002F8490(s);
    if (r) {
        a->f10 = func_0042D110()->f8;
        s32 d = D_00872F48;
        s32 n = func_002F8B30();
        s32 m = func_001EE000(d);
        a->f14 = (n + m) * 20;
    }
    return 1;
}
