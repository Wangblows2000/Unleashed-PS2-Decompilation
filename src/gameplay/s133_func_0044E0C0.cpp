#include "common.h"
extern "C" char* D_00872C64;
extern "C" char D_00872C54;
extern "C" char D_008771D0[];
extern "C" char D_00897C30[];
extern "C" float D_008709B0;
extern "C" float D_00870064;
extern "C" void func_000D2F60(char*);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" void func_000D3120(char*, int);
extern "C" int func_00216E60(char*);
extern "C" void func_00218440(char*, float);
extern "C" float func_0067B168();
extern "C" void func_002184A0(char*, float, float, float);
extern "C" void func_003400B0(int);
extern "C" void func_000DED30();
struct T { char pad[4]; char* p; };
extern "C" void func_0044E0C0(T* t) {
    if (D_00872C64 == 0) {
        if (D_00872C54 == 0) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_00897C30);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3120(D_00872C64, 0xB);
    if (func_00216E60(t->p + 0xC0)) {
        func_00218440(t->p + 0xC0, D_008709B0);
        func_002184A0(t->p + 0xC0, 1.17549435e-38f, D_00870064, func_0067B168());
    }
    if (func_00216E60(t->p + 0xD8)) {
        func_00218440(t->p + 0xD8, D_008709B0);
        func_002184A0(t->p + 0xD8, 1.17549435e-38f, D_00870064, func_0067B168());
    }
    if (func_00216E60(t->p + 0xF0)) {
        func_00218440(t->p + 0xF0, D_008709B0);
        func_002184A0(t->p + 0xF0, 1.17549435e-38f, D_00870064, func_0067B168());
    }
    func_003400B0(*(int*)(t->p + 0xBC));
    func_000DED30();
}
