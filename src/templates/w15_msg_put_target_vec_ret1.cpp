// Family template: message handler: if the pointer at +@N0@ is null return 0; otherwise
// func_@A1@(msg->ptr10, func_@A0@(p)) (C vector temporaries) and return 1. Seed ENM_DAY 0x008EBB70. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A2@(const C_@A2@& o);
    virtual ~C_@A2@() {}
};
#endif
// C_@A2@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
extern "C" C_@A2@ func_@A0@(void* p);
extern "C" C_@A2@ func_@A1@(void* dst, const C_@A2@& v);
extern "C" s32 func_@SELF@(u8* s, u8* msg) {
    void* p = *(void**)(s + @N0@);
    if (!p) return 0;
    func_@A1@(*(void**)(msg + 0x10), func_@A0@(p));
    return 1;
}
