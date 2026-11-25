// Family template: `func_@A1@(arg->m@N1@, func_@A0@(this+@N0@)); return 1;` where both callees return by
// value 16-byte objects of class C_@A2@ (vptr at +0xC, inline empty virtual destructor); the two
// temporaries are destroyed in place (vtable re-stored). Class name is a placeholder.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A2@_TMP
#define DEF_C_@A2@_TMP
struct C_@A2@ {
    u8 unk0[0xC];
    virtual ~C_@A2@() {}
};
#endif
extern "C" C_@A2@ func_@A0@(void* sub);
extern "C" C_@A2@ func_@A1@(void* p, const C_@A2@& v);
extern "C" s32 func_@SELF@(u8* self, u8* arg) {
    func_@A1@(*(void**)(arg + @N1@), func_@A0@(self + @N0@));
    return 1;
}
