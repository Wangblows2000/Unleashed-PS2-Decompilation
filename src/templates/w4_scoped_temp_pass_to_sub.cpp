// Family template: a scoped temporary constructed by func_@A0@(&tmp), passed to func_@A1@(this+@N0@, &tmp),
// then destroyed by its destructor func_@A2@(&tmp, -1) (MW complete-object flag). Address-based calls
// because the class is unknown; the temporary occupies at most 16 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4TMP16
#define DEF_W4TMP16
struct W4Tmp16 {
    u32 unk[4];
};
#endif
extern "C" void func_@A0@(W4Tmp16* tmp);
extern "C" void func_@A1@(void* sub, W4Tmp16* tmp);
extern "C" void func_@A2@(W4Tmp16* tmp, s32 flags);
extern "C" void func_@SELF@(u8* self) {
    W4Tmp16 tmp;
    func_@A0@(&tmp);
    func_@A1@(self + @N0@, &tmp);
    func_@A2@(&tmp, -1);
}
