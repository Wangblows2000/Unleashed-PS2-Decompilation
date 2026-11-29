#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
struct M { u8 b0; u8 p[3]; s32 w4; };
struct S32Str { u32 flag; u32 pad; char* p; u32 pad2; };
extern M* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_008869B0[];
extern "C" void func_00336360(void*);
extern "C" void func_00332790(S32Str*, void*, s32);
extern "C" s32 func_002173B0(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" s32 func_002C5000(s32, s32, s32, s32);
#define CS(s) (((s).flag & 1) ? (void*)(s).p : (void*)((char*)&(s) + 1))
extern "C" void func_003381B0(char* self) {
    func_00336360(self);
    u32 i = 0;
    goto test;
body:
    {
        S32Str s;
        func_00332790(&s, self, i);
        if (!func_002173B0(self + 0x1BC, CS(s))) {
            func_000D2760(&s, -1);
            return;
        }
        func_000D2760(&s, -1);
        i++;
    }
test:
    if (i < 3) goto body;
    s32 id = *(s32*)(self + 0x70);
    if (id >= 0) {
        if (!D_00873264) {
            if (!D_00872C2C) {
                func_002C2510(D_00874A00);
                __register_global_object(D_00874A00, (void*)func_002C2570, D_008869B0);
                D_00872C2C = 1;
            }
            D_00873264 = (M*)D_00874A00;
        }
        M* m = D_00873264;
        if (m != 0 && m->b0 != 0 && m->w4 != 0) func_002C5000(m->w4, id, -1, -1);
        *(s32*)(self + 0x70) = -1;
    }
    s32* q = (s32*)(self + 0x80);
    if (*q >= 0) *q = *q + 1;
}
