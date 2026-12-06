// near miss: 61/63 rows, second call: lw a1/lw a0 delay-slot order swapped
#include "common.h"
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00873234;
extern s8 D_008742D4;
extern u8 D_0099FE70[];
extern u8 D_009A0140[];
static inline void* FxMgr() {
    if (!D_00873234) {
        if (!D_008742D4) {
            func_002AF3C0(D_0099FE70);
            __register_global_object(D_0099FE70, (void*)func_002AF400, D_009A0140);
            D_008742D4 = 1;
        }
        D_00873234 = D_0099FE70;
    }
    return D_00873234;
}
struct S009907A0 {
    char pad[0xC54];
    s32 iC54;
    char padC58[0xF20 - 0xC58];
    s32 iF20;
};
extern "C" void func_009908A0(S009907A0*);
extern "C" void func_00990BB0(S009907A0*);
extern "C" void func_002AFBD0(void*, s32);
extern "C" void func_009907A0(S009907A0* s) {
    func_009908A0(s);
    func_00990BB0(s);
    func_002AFBD0(FxMgr(), s->iF20);
    s->iF20 = -1;
    func_002AFBD0(FxMgr(), s->iC54);
    s->iC54 = -1;
}
