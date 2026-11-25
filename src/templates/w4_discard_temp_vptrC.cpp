// Family template: `func_@A0@(this+@N0@, arg);` where func_@A0@ returns by value a 16-byte object of
// class C_@A1@ (vptr at +0xC, inline empty virtual destructor); the discarded temporary is destroyed in
// place, which only re-stores its vtable. Class name is a placeholder (C_<vtable address>).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A1@_TMP
#define DEF_C_@A1@_TMP
struct C_@A1@ {
    u8 unk0[0xC];
    virtual ~C_@A1@() {}
};
#endif
extern "C" C_@A1@ func_@A0@(void* sub, void* arg);
extern "C" void func_@SELF@(u8* self, void* arg) {
    func_@A0@(self + @N0@, arg);
}
