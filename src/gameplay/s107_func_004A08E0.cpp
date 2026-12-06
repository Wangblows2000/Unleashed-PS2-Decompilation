#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct B56 { u32 d[14]; };
extern S509 D_00877120;
extern W19B D_00898290;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void* func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, void*, void*);
extern "C" u8 D_0085B670[];
extern "C" u8 D_0085B6A0[];
struct S { char p0[0x1C]; void* v1c; char p1[0x48 - 0x20]; void* v48; char p2[0x170 - 0x4C]; B56 blk; s32 arr[0x100]; };
extern "C" S* GimRingGenerator2_Construct(char* self, B56* a1) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00898290);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(self, a1, func_000E5540(D_00872CD8, 5));
    S* s = (S*)self;
    s->v1c = D_0085B670;
    s->v48 = D_0085B6A0;
    s->blk = *a1;
    *(s32*)(self + 0x5A8) = 0;
    for (s32 i = 0; i < 0x100; i++) s->arr[i] = 0;
    return s;
}
/* GimRingGenerator2_Construct was func_004A08E0 (address 0x004A08E0); evidence: analysis/naming/names.csv */
