#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void* func_002A6A10(void*);
extern "C" void func_002A6940(void*, void*);
extern "C" void* func_002A6910(void*);
extern "C" void func_002A6830(void*, void*);
extern "C" void* func_002A6140(void*);
extern "C" void* func_002A6340(void*);
extern "C" void func_002A6110(void*, void*);
extern "C" void func_002A77E0();
extern "C" u8 D_008731A0[4];
extern "C" u8 D_008731A4[4];
extern "C" void func_002A67A0() {
    void* a = func_000D6BD0(0xC);
    void* r = a;
    if (a) r = func_002A6A10(a);
    func_002A6940(D_008731A0, r);
    void* b = func_000D6BD0(0x10);
    r = b;
    if (b) r = func_002A6910(b);
    func_002A6830(D_008731A4, r);
    void* s0 = func_002A6140(D_008731A0);
    char tmp[0x10];
    void* t = func_002A6340(tmp);
    func_002A6110(s0, t);
    func_002A77E0();
}
