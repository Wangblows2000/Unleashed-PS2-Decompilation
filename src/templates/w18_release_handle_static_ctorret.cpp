// Family template: constructor/destructor-style function: if self != 0 and the handle at self+@N0@ is not -1,
// release it through the shared function-local static manager (pointer cache D_00873234, guard byte
// D_@A2@, static object D_@A0@, constructor func_002AF3C0, destructor func_002AF400 registered via node
// D_@A1@) with func_002AFBD0(manager, handle), set handle = -1; then if (s16)flags > 0 call func_@A3@(self).
// Returns self. Roles TENTATIVE.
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
extern s8 D_@A2@;
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern "C" void func_@A3@(void*);
extern "C" u8* func_@SELF@(u8* s, s16 n) {
    if (s != 0) {
        if (*(s32*)(s + @N0@) != -1) {
            if (!D_00873234) {
                if (!D_@A2@) {
                    func_002AF3C0(D_@A0@);
                    __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
                    D_@A2@ = 1;
                }
                D_00873234 = D_@A0@;
            }
            func_002AFBD0(D_00873234, *(s32*)(s + @N0@));
            *(s32*)(s + @N0@) = -1;
        }
        if (n > 0) func_@A3@(s);
    }
    return s;
}
