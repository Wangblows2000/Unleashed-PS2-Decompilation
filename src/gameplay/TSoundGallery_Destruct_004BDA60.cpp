#include "common.h"
extern "C" void func_002C2510(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C2570(void*);
extern "C" void func_002C07B0(void*);
extern "C" void func_000D6BF0(void*);
extern "C" void TObject_Destruct(void*, int);
extern "C" char D_00874A00[];
extern "C" char D_00898470[];
extern "C" u8 D_0085BD70[];
extern "C" char* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" int D_008738FC;
struct Inst { int pad[2]; void* f8; };
static inline Inst* I() {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00898470);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return (Inst*)D_00873264;
}
extern "C" char* TSoundGallery_Destruct(char* s, s16 n) {
    if (s) {
        *(void**)(s + 0x1C) = D_0085BD70;
        if (I()->f8) func_002C07B0(I()->f8);
        func_000D6BF0(*(void**)(s + 0x20));
        D_008738FC = 0;
        TObject_Destruct(s, 0);
        if (n > 0) func_000D6BF0(s);
    }
    return s;
}
/* TSoundGallery_Destruct was func_004BDA60 (address 0x004BDA60); evidence: analysis/naming/names.csv */
