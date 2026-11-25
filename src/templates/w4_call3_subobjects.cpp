// Family template: three calls on embedded sub-objects of this: func_@A0@(this+@N0@),
// func_@A1@(this+@N1@), func_@A2@(this+@N2@) (callees may coincide). Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_FUNC_@A0@
#define DEF_FUNC_@A0@
extern "C" void func_@A0@(void* a);
#endif
#ifndef DEF_FUNC_@A1@
#define DEF_FUNC_@A1@
extern "C" void func_@A1@(void* a);
#endif
#ifndef DEF_FUNC_@A2@
#define DEF_FUNC_@A2@
extern "C" void func_@A2@(void* a);
#endif
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@);
    func_@A1@(self + @N1@);
    func_@A2@(self + @N2@);
}
