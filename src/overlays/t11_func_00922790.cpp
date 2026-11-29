#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948A10[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AFBD0(void* m, s32 id);
}
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948A10);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
struct O_00922790 {
    u8 pad0[0xC80];
    s32 iC80;
    s32 iC84;
    s32 iC88;
    s32 iC8C;
    u8 padC90[0x15E0 - 0xC90];
    s32 ids[2][2];
};
extern "C" void func_00922C80(O_00922790* self);
extern "C" void func_00923350(O_00922790* self);
extern "C" void func_00922790(O_00922790* self) {
    if (self->iC8C) {
        func_00922C80(self);
    } else {
        self->iC88 = 1;
        self->iC80 = 0;
        self->iC84 = 0;
        for (s32 i = 0; i < 2; i++) {
            for (s32 j = 0; j < 2; j++) {
                s32* p = &self->ids[i][j];
                if (*p >= 0) {
                    func_002AFBD0(GetMgr2(), *p);
                    *p = -1;
                }
            }
        }
        func_00923350(self);
    }
}
