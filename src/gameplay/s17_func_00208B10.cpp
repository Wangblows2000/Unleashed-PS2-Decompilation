#include "common.h"
struct O { char pad[0x70]; char* f; };
extern "C" void* func_00164070(void*);
extern "C" void* func_0018A420(void*);
extern "C" void func_0027D0E0(void*, void*);
extern "C" void func_00208B10(void* a, int i) {
    void* t = func_00164070(func_00164070(a));
    O* o = (O*)func_00164070(a);
    func_0027D0E0(func_0018A420(t), o->f + (i << 4));
}
