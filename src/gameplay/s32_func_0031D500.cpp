#include "common.h"
struct S32Obj0031D500 { s32 a; s32 b; s32 c; };
extern u8 D_0087C600[];
extern s8 D_00872CEC;
extern void* D_00873234;
extern "C" void func_002AF3C0(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002AFBD0(void*, s32);
extern "C" void func_002AF400(void);
extern "C" void func_008867F0(void);
extern "C" void func_0031D500(S32Obj0031D500* self) {
    self->a = 0;
    self->b = 0;
    if (self->c >= 0) {
        if (D_00873234 == 0) {
            if (D_00872CEC == 0) {
                func_002AF3C0(D_0087C600);
                func_00539F80(D_0087C600, (void*)func_002AF400, (void*)func_008867F0);
                D_00872CEC = 1;
            }
            D_00873234 = D_0087C600;
        }
        func_002AFBD0(D_00873234, self->c);
    }
    self->c = -1;
}
