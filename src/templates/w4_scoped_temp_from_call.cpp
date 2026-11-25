// Family template: a scoped temporary constructed by func_@A1@(&tmp, func_@A0@(this)), used by
// func_@A2@(&tmp, this, a, b), then destroyed by func_@A3@(&tmp, -1) (MW complete-object flag).
// Address-based calls because the class is unknown; the temporary occupies at most 16 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4TMP16
#define DEF_W4TMP16
struct W4Tmp16 {
    u32 unk[4];
};
#endif
extern "C" void* func_@A0@(void* self);
extern "C" void func_@A1@(W4Tmp16* tmp, void* src);
extern "C" void func_@A2@(W4Tmp16* tmp, void* self, void* a, void* b);
extern "C" void func_@A3@(W4Tmp16* tmp, s32 flags);
extern "C" void func_@SELF@(void* self, void* a, void* b) {
    W4Tmp16 tmp;
    func_@A1@(&tmp, func_@A0@(self));
    func_@A2@(&tmp, self, a, b);
    func_@A3@(&tmp, -1);
}
