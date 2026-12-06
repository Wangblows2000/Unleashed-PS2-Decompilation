#include "common.h"
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void TMainTask_Destruct();
extern "C" u8 D_00898370[];
extern "C" int func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_0085B9D0[];
extern "C" u8 D_0085BA00[];
struct O { char p0[0x1C]; void* v1c; char p1[0x28]; void* v48; char p2[0x170-0x4C]; u8 b170; char p3[3]; int w[13]; int a8, ac, b0; };
extern "C" O* GimSonicDGFeeler_Construct(O* self, int* src) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00898370);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(self, src, func_000E5540(D_00872CD8, 8));
    self->v1c = D_0085B9D0;
    self->v48 = D_0085BA00;
    self->b170 = 0;
    int* d = self->w; int n = 13;
    do { *d = *src; src++; d++; n--; } while (n > 0);
    self->a8 = 0; self->ac = 0; self->b0 = 0;
    return self;
}
/* GimSonicDGFeeler_Construct was func_004A8540 (address 0x004A8540); evidence: analysis/naming/names.csv */
