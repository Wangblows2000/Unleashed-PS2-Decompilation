// -O0. Lazily creates a singleton (ptr and guard in gp, ctor func_000E1670, dtor func_000E16E0), calls func_000E1DB0(instance, 0), then clears the byte pointed to by the argument.
// Names unknown.
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" u8 D_00874C40[];
extern "C" u8 D_008979D0[];
extern "C" void func_000E1670(void* self);
extern "C" void func_000E16E0(void* self, s32 flags);
extern "C" void func_000E1DB0(void* self, int a);
extern "C" void func_0043CC10(u8* o) {
    void* b;
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            __register_global_object(D_00874C40, (void*)func_000E16E0, D_008979D0);
            D_00872C34 = 1;
        }
        void* a = D_00874C40;
        D_00872CC0 = a;
    }
    b = D_00872CC0;
    func_000E1DB0(b, 0);
    *o = 0;
}
