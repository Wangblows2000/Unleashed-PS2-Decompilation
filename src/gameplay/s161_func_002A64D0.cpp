#include "common.h"
extern "C" s32 D_008731A0;
extern "C" void* func_002A6140(void* p);
extern "C" void* func_002A6390(void* p, void* a);
extern "C" void func_002A6530(void* t, void* v);
extern "C" void func_002A6520(void* t);
extern "C" void func_002A6230(void* t);
struct T16 { char b[16]; };
extern "C" void func_002A64D0(void* a) {
    T16 t;
    func_002A6530(&t, func_002A6390(func_002A6140(&D_008731A0), a));
    func_002A6520(&t);
    func_002A6230(&t);
}
