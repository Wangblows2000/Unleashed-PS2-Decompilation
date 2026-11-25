// Family template: a scoped temporary object: constructed by func_@A0@(&tmp), used by
// func_@A1@(&tmp, this), then destroyed by its destructor func_@A2@(&tmp, -1) (MW complete-object flag).
// Written with address-based calls because the class is unknown; the temporary occupies 8 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4TMP8
#define DEF_W4TMP8
struct W4Tmp8 {
    u32 unk0;
    u32 unk4;
};
#endif
extern "C" void func_@A0@(W4Tmp8* tmp);
extern "C" void func_@A1@(W4Tmp8* tmp, void* self);
extern "C" void func_@A2@(W4Tmp8* tmp, s32 flags);
extern "C" void func_@SELF@(void* self) {
    W4Tmp8 tmp;
    func_@A0@(&tmp);
    func_@A1@(&tmp, self);
    func_@A2@(&tmp, -1);
}
