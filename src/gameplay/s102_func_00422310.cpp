#include "common.h"
class CO_003172D0_003171F0 { public: char pad[8]; CO_003172D0_003171F0(); ~CO_003172D0_003171F0(); };
extern "C" f32 func_00317400(void* p);
extern "C" f32 func_00317410(void* p);
extern "C" void func_00317430(void* p, f32 v);
extern "C" void func_00317440(void* p, f32 v);
extern "C" void func_00421620(void* a, void* b);
struct O { char pad[4]; f32 x; f32 y; };
extern "C" void func_00422310(char* self) {
    CO_003172D0_003171F0 l;
    O* o = *(O**)(self + 0x4C);
    f32 h = o->x / 2.0f;
    func_00317430(&l, (func_00317400(&l) - h) / h);
    o = *(O**)(self + 0x4C);
    h = o->y / 2.0f;
    func_00317440(&l, (func_00317410(&l) - h) / h);
    func_00421620(*(void**)(self + 0x4C), &l);
}
