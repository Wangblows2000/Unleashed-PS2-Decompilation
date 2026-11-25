// Family template: 6 calls on embedded sub-objects of this: func_@A0@(this+@N0@), func_@A1@(this+@N1@), func_@A2@(this+@N2@), func_@A3@(this+@N3@), func_@A4@(this+@N4@), func_@A5@(this+@N5@) (callees may coincide).
// Real names and types unknown.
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
#ifndef DEF_FUNC_@A3@
#define DEF_FUNC_@A3@
extern "C" void func_@A3@(void* a);
#endif
#ifndef DEF_FUNC_@A4@
#define DEF_FUNC_@A4@
extern "C" void func_@A4@(void* a);
#endif
#ifndef DEF_FUNC_@A5@
#define DEF_FUNC_@A5@
extern "C" void func_@A5@(void* a);
#endif
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@);
    func_@A1@(self + @N1@);
    func_@A2@(self + @N2@);
    func_@A3@(self + @N3@);
    func_@A4@(self + @N4@);
    func_@A5@(self + @N5@);
}
