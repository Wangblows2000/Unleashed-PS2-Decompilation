#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_0087436C;
extern "C" u8 D_009A6740[];
extern "C" u8 D_009A6730[];
extern "C" u8 D_0086CD30[];
extern "C" u8 D_0086CD60[];
extern "C" u8 D_0086CAC8[];
extern "C" u8 D_007C2DD0[];
extern "C" char* const D_009A4568[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, s32 f);
extern "C" void func_00539F80(void* o, void* d, void* m);
extern "C" void* func_000E5540(void* h, s32 n);
extern "C" void Gimmick_Construct(void* p, void* h);
extern "C" void NNObject_Construct(void* p);
extern "C" void NNTexList_Construct(void* p);
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void CVector_Construct49(void* p);
extern "C" void func_002F37A0(void* p);
extern "C" void func_001FA1B0(void* d, const void* s);
extern "C" void func_001F9D70(void* d, const void* s);
static inline void* Heap() {
    if (!D_00872CD8) {
        if (!D_0087436C) {
            TMainTask_Construct(D_009A6740);
            func_00539F80(D_009A6740, (void*)TMainTask_Destruct, D_009A6730);
            D_0087436C = 1;
        }
        D_00872CD8 = D_009A6740;
    }
    return D_00872CD8;
}
struct M { u8 b[0x40]; };
struct P { f32 x, y, z, w; u8 v10[0x10]; u8 v20[0x10]; };
extern "C" char* BossIceBomb_Construct_MORAY(char* p, P* s) {
    Gimmick_Construct(p, func_000E5540(Heap(), 8));
    *(void**)(p + 0x1C) = D_0086CD30;
    *(void**)(p + 0x48) = D_0086CD60;
    *(u8*)(p + 0x170) = 0;
    NNObject_Construct(p + 0x174);
    NNTexList_Construct(p + 0x190);
    *(f32*)(p + 0x1B0) = s->x;
    *(f32*)(p + 0x1B4) = s->y;
    *(f32*)(p + 0x1B8) = s->z;
    *(f32*)(p + 0x1BC) = s->w;
    *(void**)(p + 0x1CC) = D_0086CAC8;
    func_001F9760(p + 0x1C0, s->v10);
    *(void**)(p + 0x1DC) = D_0086CAC8;
    func_001F9760(p + 0x1D0, s->v20);
    *(s32*)(p + 0x1E0) = 0;
    *(void**)(p + 0x1FC) = D_0086CAC8;
    func_001F9760(p + 0x1F0, D_007C2DD0);
    *(s32*)(p + 0x200) = 0;
    *(s32*)(p + 0x204) = 0;
    *(s32*)(p + 0x20C) = 0x708;
    *(s32*)(p + 0x210) = -1;
    CVector_Construct49(p + 0x220);
    func_002F37A0(p + 0x250);
    *(u8*)(p + 0x254) = 0;
    *(s32*)(p + 0x258) = 1;
    *(s32*)(p + 0x25C) = 0;
    *(s32*)(p + 0x260) = 0;
    *(char**)p = D_009A4568[0];
    M m;
    func_001FA1B0(&m, p + 0x1B0);
    func_001F9D70(p + 0xC0, p + 0x1C0);
    return p;
}
