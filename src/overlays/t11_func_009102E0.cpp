#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_009488D0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AFBD0(void* m, s32 id);
}
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_009488D0);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
struct T_009102E0 { u8 pad0[4]; u16 flags; };
struct O_009102E0 {
    u8 pad0[0xBBC];
    T_009102E0* pBBC;
    T_009102E0* pBC0[4];
    u8 padBD0[0xBDC - 0xBD0];
    s32 ids[2];
};
extern "C" void func_009102E0(O_009102E0* self) {
    T_009102E0* p = self->pBBC;
    if (p) {
        p->flags |= 1;
        self->pBBC = 0;
    }
    for (s32 i = 0; i < 4; i++) {
        T_009102E0* q = self->pBC0[i];
        if (q) {
            q->flags |= 1;
            self->pBC0[i] = 0;
        }
    }
    for (s32 j = 0; j < 2; j++) {
        s32* id = &self->ids[j];
        if (*id >= 0) {
            func_002AFBD0(GetMgr2(), *id);
            *id = -1;
        }
    }
}
