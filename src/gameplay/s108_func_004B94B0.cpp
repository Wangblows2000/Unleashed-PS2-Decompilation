#include "common.h"
extern "C" int func_00216E60(void*);
extern "C" void func_00217220(void*);
extern "C" void func_00216E70(void*);
extern "C" int func_000FD610(void*);
extern "C" void func_00223570(void*, void*);
extern "C" void func_000FD190(void*);
extern "C" void MovieManager_Construct(void*);
extern "C" void MovieManager_Destruct();
extern "C" void func_0023BC40(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" u8 D_00880E70[];
extern "C" u8 D_00898450[];
extern "C" void* D_008730B0;
extern "C" s8 D_008730B4;
struct H { char p[4]; u16 f; };
extern "C" void func_004B94B0(char* s) {
    if (*(H**)(s + 0x19C)) {
        if (D_008730B0 == 0) {
            if (D_008730B4 == 0) {
                MovieManager_Construct(D_00880E70);
                func_00539F80(D_00880E70, (void*)MovieManager_Destruct, D_00898450);
                D_008730B4 = 1;
            }
            D_008730B0 = D_00880E70;
        }
        func_0023BC40(D_008730B0);
        H* h = *(H**)(s + 0x19C);
        h->f |= 1;
        *(H**)(s + 0x19C) = 0;
    }
    if (func_00216E60(s + 0x2E4)) {
        func_00217220(s + 0x2E4);
        func_00216E70(s + 0x2E4);
        if (func_000FD610(s + 0x2B8)) {
            func_00223570(s + 0x18C, s + 0x2B8);
            func_000FD190(s + 0x2B8);
        }
    }
}
