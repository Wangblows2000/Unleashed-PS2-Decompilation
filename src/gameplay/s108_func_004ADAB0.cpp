#include "common.h"
class Y { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
struct T { char p[4]; struct U* t; };
struct U { char p[0x590]; Y* y; };
struct S { char p[4]; U* u; };
extern "C" void func_004AB370(U*);
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000D3120(void*, int);
extern "C" void* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" u8 D_008771D0[];
extern "C" u8 D_008983F0[];
extern "C" void func_004ADAB0(S* s) {
    func_004AB370(s->u);
    if (D_00872C64 == 0) {
        if (D_00872C54 == 0) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_008983F0);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3120(D_00872C64, 0xB);
    Y* y = s->u->y;
    if (y) y->v1();
}
