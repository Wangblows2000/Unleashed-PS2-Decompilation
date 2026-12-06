#include "common.h"
extern "C" void func_002C2510(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C2570(void*);
extern "C" void func_002C5000(void*, void*, int, int);
extern "C" void func_000FAF80(void*);
extern "C" void func_000D6BF0(void*);
extern "C" void func_004A8B60(void*);
extern "C" void func_00108F90(void*);
extern "C" void Gimmick_Destruct(void*, int);
extern "C" char D_00874A00[];
extern "C" char D_00898380[];
extern "C" char D_00898360[];
extern "C" u8 D_0085B9D0[];
extern "C" u8 D_0085BA00[];
extern "C" char* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" s32 D_008738BC;
extern "C" s8 D_008738B8;
struct Inst { u8 on; char pad[3]; void* f4; };
static inline Inst* I() {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00898380);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return (Inst*)D_00873264;
}
extern "C" char* GimSonicDGFeeler_Destruct(char* s, s16 n) {
    if (s) {
        *(void**)(s + 0x1C) = D_0085B9D0;
        *(void**)(s + 0x48) = D_0085BA00;
        func_004A8B60(s);
        func_00108F90(s);
        void* h = *(void**)(s + 0x1B4);
        Inst* p = I();
        if (p) {
            if (p->on) {
                if (p->f4) func_002C5000(p->f4, h, -1, -1);
            }
        }
        if (*(u8*)(s + 0x170)) {
            if (D_008738BC > 0) {
                if (--D_008738BC == 0) {
                    func_000FAF80(D_00898360);
                    D_008738B8 = 0;
                }
                *(u8*)(s + 0x170) = 0;
            }
        }
        Gimmick_Destruct(s, 0);
        if (n > 0) func_000D6BF0(s);
    }
    return s;
}
/* GimSonicDGFeeler_Destruct was func_004A8630 (address 0x004A8630); evidence: analysis/naming/names.csv */
