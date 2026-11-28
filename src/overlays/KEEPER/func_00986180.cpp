#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF860(void* mgr, s32 handle);
extern "C" void func_002AFC50(void* mgr, s32 handle);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
struct E { s32 h; s32 x; };
struct O { u8 u0[0x12A0]; E e[10]; };
extern "C" void func_00986180(O* s, u32 i) {
    if (i < 10) {
        if (!D_00873234) {
            if (!D_008744BC) {
                func_002AF3C0(D_0099F750);
                __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F740);
                D_008744BC = 1;
            }
            D_00873234 = D_0099F750;
        }
        if (func_002AF860(D_00873234, s->e[i].h)) {
            if (!D_00873234) {
                if (!D_008744BC) {
                    func_002AF3C0(D_0099F750);
                    __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F740);
                    D_008744BC = 1;
                }
                D_00873234 = D_0099F750;
            }
            func_002AFC50(D_00873234, s->e[i].h);
            s->e[i].h = -1;
            s->e[i].x = 0;
        }
    }
}
