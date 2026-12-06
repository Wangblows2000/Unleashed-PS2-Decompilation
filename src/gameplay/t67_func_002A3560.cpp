#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct M8 { s32 a, b; };
extern "C" M8 D_00872D74;
extern "C" s8 D_00872D70;
extern "C" M8* D_00873314;
extern "C" u8 D_008854D0[];
extern "C" void func_00307EC0(void*);
extern "C" void func_00307F00(void*, s32);
extern "C" void HeapStack_Push(s32);
extern "C" void HeapStack_Pop();
extern "C" void func_00307F60(void*, M8*, void*);
extern "C" void func_00307FF0(M8*);
extern "C" void SquirrelObject_Destruct(void*, s32);
class Obj { public: s32 x0; s32 x4; virtual void v0(void*); };
static inline M8* mgr() {
    if (!D_00873314) {
        if (!D_00872D70) {
            func_00307EC0(&D_00872D74);
            __register_global_object(&D_00872D74, (void*)func_00307F00, D_008854D0);
            D_00872D70 = 1;
        }
        D_00873314 = &D_00872D74;
    }
    return D_00873314;
}
extern "C" void func_002A3560(Obj* self, void* a, s32 b) {
    u8 t[0x10];
    HeapStack_Push(0xB);
    M8* m = mgr();
    func_00307F60(t, m, a);
    self->x0 = b;
    self->v0(t);
    func_00307FF0(m);
    HeapStack_Pop();
    SquirrelObject_Destruct(t, -1);
}
