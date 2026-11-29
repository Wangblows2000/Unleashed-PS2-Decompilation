#include "common.h"
struct V2 { f32 x, y; };
extern "C" V2 func_002826B0(void* p);
extern "C" void func_0028F530(f32* a, f32* b);
extern "C" V2 func_00282600(void* p) {
    V2 r;
    r = func_002826B0(p);
    func_0028F530(&r.x, &r.y);
    return r;
}
