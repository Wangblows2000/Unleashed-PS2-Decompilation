// Family template: `func_@A0@(arg->m@N1@, this + @N0@); return 1;` where func_@A0@ returns by value a
// 16-byte object of class C_@A1@ (vptr at +0xC, inline empty virtual destructor); the discarded
// temporary is destroyed in place (vtable re-stored). Class name is a placeholder (C_<vtable address>).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A1@_TMP
#define DEF_C_@A1@_TMP
struct C_@A1@ {
    u8 unk0[0xC];
    virtual ~C_@A1@() {}
};
#endif
extern "C" C_@A1@ func_@A0@(void* p, void* sub);
extern "C" s32 func_@SELF@(u8* self, u8* arg) {
    func_@A0@(*(void**)(arg + @N1@), self + @N0@);
    return 1;
}
