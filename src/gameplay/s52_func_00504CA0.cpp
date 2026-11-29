#include "common.h"
struct O { void* f0; void* f4; void* f8; };
extern "C" void func_00696E68(void* p);
extern "C" void func_00696B78(void);
extern "C" void func_000D6700(void* p);
extern "C" void func_00504CA0(O* o) {
    func_00696E68(o);
    if (o->f4) { func_000D6700(o->f4); o->f4 = 0; }
    if (o->f0) { func_000D6700(o->f0); o->f0 = 0; }
    func_00696B78();
    if (o->f8) { func_000D6700(o->f8); o->f8 = 0; }
}
