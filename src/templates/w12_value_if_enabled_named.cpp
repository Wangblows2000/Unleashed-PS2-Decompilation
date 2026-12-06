// Family template: `int Value(const char* s)`: 0 when the `enabled` byte at +0 is clear, or when s is
// non-null and differs from the name at +0x48 (func_00681890, strcmp-like); otherwise `obj (+4) ?
// func_@A0@(obj) : 0`. Field meanings TENTATIVE (same object as the Squirrel getter at 0x0023ED10).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_ISACT
#define DEF_W12_ISACT
struct W12IsActSelf {
    u8 enabled;
    void* obj;
    u8 unk8[0x40];
    char name[4];
};
extern "C" s32 func_00681890(const char* a, const char* b);
#endif
extern "C" s32 func_@A0@(void* obj);
extern "C" s32 func_@SELF@(W12IsActSelf* self, const char* s) {
    if (self->enabled) {
        if (s && func_00681890(s, self->name)) return 0;
        if (self->obj) return func_@A0@(self->obj);
    }
    return 0;
}
