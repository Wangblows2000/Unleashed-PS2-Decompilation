// Family template: if self->@N1@ (array of {handle, x} entries, allocated with a 16-byte header) is set:
// release @N0@ handles through the shared function-local static manager (pointer cache D_00873234, guard byte
// D_@A2@, static object D_@A0@, constructor func_002AF3C0, destructor func_002AF400 registered via node
// D_@A1@) with func_002AFBD0(manager, entry.handle); free the array with func_@A3@(array - 0x10) and clear the
// pointer. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_HANDLE_MGR
#define DEF_W18_HANDLE_MGR
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 handle);
extern void* D_00873234;
#endif
struct E_@SELF@ { s32 h; s32 x; };
struct O_@SELF@ { u8 u0[@N1@]; E_@SELF@* arr; };
extern s8 D_@A2@;
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern "C" void func_@A3@(void*);
extern "C" void func_@SELF@(O_@SELF@* s) {
    if (s->arr != 0) {
        for (u32 i = 0; i < @N0@; i++) {
            if (!D_00873234) {
                if (!D_@A2@) {
                    func_002AF3C0(D_@A0@);
                    __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
                    D_@A2@ = 1;
                }
                D_00873234 = D_@A0@;
            }
            func_002AFBD0(D_00873234, s->arr[i].h);
        }
        if (s->arr != 0) func_@A3@((u8*)s->arr - 0x10);
        s->arr = 0;
    }
}
