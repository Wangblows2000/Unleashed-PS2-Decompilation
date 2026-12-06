#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 id);
extern void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
extern u8 D_008914E0[];
static inline void Mgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            __register_global_object(D_0087C600, (void*)func_002AF400, D_008914E0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }

}
struct S { u8 pad[0x3C]; s32 ids[8]; };
extern "C" S* func_003EBC70(S* s, s16 flags) {
    if (s) {
        for (s32 i = 0; i < 8; i++) {
            s32* p = &s->ids[i];
            if (*p != -1) {
                Mgr();
                u32 id = *p;
                func_002AFBD0(D_00873234, id);
                *p = -1;
            }
        }
        if (flags > 0) func_000D6BF0(s);
    }
    return s;
}
