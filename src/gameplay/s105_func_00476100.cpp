#include "common.h"
extern "C" void func_002C2510(void* p);
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_002C2570();
extern "C" void func_002C1A00(void* a, s32 b, s32 c);
extern "C" char D_00874A00[];
extern "C" char D_00897F70[];
extern "C" char D_00872C2C;
struct S476100 { u8 b0; char pad[7]; void* p8; };
extern "C" S476100* D_00873264;
extern "C" s32 func_00476100(void* unused, s32 a) {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00897F70);
            D_00872C2C = 1;
        }
        D_00873264 = (S476100*)D_00874A00;
    }
    S476100* p = D_00873264;
    if (p) {
        if (p->b0) {
            if (p->p8) {
                func_002C1A00(p->p8, 6, a);
                return 0;
            }
        }
    }
    return -1;
}
