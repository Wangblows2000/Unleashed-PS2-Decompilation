#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90(void*, s32);
extern void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_008771D0[];
extern u8 D_00886A00[];
struct Obj { u8 p[0x120]; s32 f120; };
struct H {
    Obj** pp;
    Obj* get() { return pp ? *pp : 0; }
};
struct S { u8 p[0x10]; H* f10; };
extern "C" void func_000F6200(Obj* o);
extern "C" void func_000F6280(Obj* o);
extern "C" void func_000F6260(Obj* o);
extern "C" void func_000D3120(void* m, s32 n);
static inline void* inst() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            __register_global_object(D_008771D0, (void*)func_000D2F90, D_00886A00);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
extern "C" void func_0033D880(S* s) {
    bool flag = false;
    if (s->f10->get()) {
        func_000F6200(s->f10->get());
        if (s->f10->get()->f120) {
            flag = true;
            func_000F6280(s->f10->get());
        }
    }
    func_000D3120(inst(), 0xB);
    if (flag) func_000F6260(s->f10->get());
}
