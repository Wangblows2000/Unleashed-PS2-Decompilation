#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_0087436C;
extern "C" u8 D_009A6740[];
extern "C" u8 D_009A6840[];
extern "C" u8 D_0086CEF0[];
extern "C" u8 D_0086CF20[];
extern "C" u8 D_0086CAC8[];
extern "C" u8 D_007C2DE0[];
extern "C" char* const D_009A4C28[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, s32 f);
extern "C" void func_00539F80(void* o, void* d, void* m);
extern "C" void* func_000E5540(void* h, s32 n);
extern "C" void Gimmick_Construct(void* p, void* h);
extern "C" void NNObject_Construct(void* p);
extern "C" void NNTexList_Construct(void* p);
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void CVector_Construct49(void* p);
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001F9E80(void* d, const void* s);
extern "C" void func_001FA0B0(void* d, const void* s);
static inline void* Heap() {
    if (!D_00872CD8) {
        if (!D_0087436C) {
            TMainTask_Construct(D_009A6740);
            func_00539F80(D_009A6740, (void*)TMainTask_Destruct, D_009A6840);
            D_0087436C = 1;
        }
        D_00872CD8 = D_009A6740;
    }
    return D_00872CD8;
}
struct P { f32 x, y, z, w; u8 v10[0x10]; f32 f20; f32 f24; };
extern "C" char* BossIceWall_Construct_MORAY(char* p, P* s) {
    Gimmick_Construct(p, func_000E5540(Heap(), 8));
    *(void**)(p + 0x1C) = D_0086CEF0;
    *(void**)(p + 0x48) = D_0086CF20;
    *(u8*)(p + 0x170) = 0;
    NNObject_Construct(p + 0x174);
    NNTexList_Construct(p + 0x190);
    *(f32*)(p + 0x1B0) = s->x;
    *(f32*)(p + 0x1B4) = s->y;
    *(f32*)(p + 0x1B8) = s->z;
    *(f32*)(p + 0x1BC) = s->w;
    *(void**)(p + 0x1CC) = D_0086CAC8;
    func_001F9760(p + 0x1C0, s->v10);
    *(s32*)(p + 0x1D0) = 0;
    *(s32*)(p + 0x1D4) = 0;
    *(f32*)(p + 0x1D8) = s->f20;
    *(s32*)(p + 0x1DC) = 0;
    *(f32*)(p + 0x1E0) = s->f24;
    CVector_Construct49(p + 0x1F0);
    *(s32*)(p + 0x220) = 0xE10;
    *(u8*)(p + 0x224) = 0;
    *(s32*)(p + 0x228) = 1;
    *(char**)p = D_009A4C28[0];
    func_001FA490(p + 0xC0, D_007C2DE0);
    func_001F9E80(p + 0xC0, p + 0x1B0);
    func_001FA0B0(p + 0xC0, p + 0x1C0);
    return p;
}
