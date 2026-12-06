#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void TObject_Construct(void* p, void* a);
extern "C" void __construct_array(void* p, void* ctor, void* dtor, int size, int n);
extern "C" void func_00440B80();
extern "C" void func_004408D0();
extern "C" u8 D_00859420[];
extern void* D_00872118;
struct E_00440CD0 { char pad[0x20]; void* p20; E_00440CD0* p24; };
struct S_00440CD0 {
    void* vt; char pad[0x18]; void* vt1C; void* a20; int a24, a28, a2C, a30, a34, a38, a3C, a40;
    E_00440CD0* p44; E_00440CD0 e[16];
};
extern S_00440CD0* D_008736C4;
extern "C" S_00440CD0* func_00440CD0(void* a) {
    if (D_008736C4) return D_008736C4;
    S_00440CD0* p;
    if ((p = (S_00440CD0*)func_000D6BD0(0x2C8)) != 0) {
        TObject_Construct(p, a);
        p->vt1C = D_00859420;
        p->a20 = 0;
        p->a24 = 0;
        p->a28 = 0;
        p->a2C = 0;
        p->a38 = 0;
        p->a3C = 0;
        p->a40 = 0;
        p->p44 = 0;
        p->a34 = 0;
        p->a30 = 0;
        __construct_array(p->e, (void*)func_00440B80, (void*)func_004408D0, 0x28, 0x10);
        p->vt = D_00872118;
        for (int i = 0; i < 16; i++) {
            char* b = (char*)p + i * 0x28;
            E_00440CD0* e = (E_00440CD0*)(b + 0x48);
            E_00440CD0* old = p->p44;
            p->p44 = e;
            *(E_00440CD0**)(b + 0x6C) = old;
            if (old) old->p20 = e;
            e->p20 = &p->a20;
        }
        D_008736C4 = p;
    }
    return p;
}
