#include "common.h"
extern "C" void func_002C2510(void* p);
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_002C2570();
extern "C" s32 func_002C5000(void* a, s32 b, s32 c, s32 d);
extern "C" char D_00874A00[];
extern "C" char D_008914F0[];
extern "C" char D_00872C2C;
struct S3EAEF0 { u8 b0; char pad[3]; void* p4; };
extern "C" S3EAEF0* D_00873264;
extern "C" void func_003EAEF0(char* self) {
    s32 id = *(s32*)(self + 0xC);
    if (id >= 0) {
        if (D_00873264 == 0) {
            if (D_00872C2C == 0) {
                func_002C2510(D_00874A00);
                func_00539F80(D_00874A00, func_002C2570, D_008914F0);
                D_00872C2C = 1;
            }
            D_00873264 = (S3EAEF0*)D_00874A00;
        }
        S3EAEF0* p = D_00873264;
        if (p) {
            if (p->b0) {
                if (p->p4) {
                    func_002C5000(p->p4, id, -1, -1);
                }
            }
        }
        *(s32*)(self + 0xC) = -1;
    }
}
