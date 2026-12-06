#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_0087436C;
extern "C" u8 D_009A6740[];
extern "C" u8 D_009A6920[];
extern "C" u8 D_0086D420[];
extern "C" char* const D_009A5938[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, s32 f);
extern "C" void func_00539F80(void* o, void* d, void* m);
extern "C" void* func_000E5540(void* h, s32 n);
extern "C" void TObject_Construct(void* p, void* h);
extern "C" void func_0067ECC8(void* p, s32 v, s32 n);
static inline void* Heap() {
    if (!D_00872CD8) {
        if (!D_0087436C) {
            TMainTask_Construct(D_009A6740);
            func_00539F80(D_009A6740, (void*)TMainTask_Destruct, D_009A6920);
            D_0087436C = 1;
        }
        D_00872CD8 = D_009A6740;
    }
    return D_00872CD8;
}
extern "C" char* BossIceWallManager_Construct_MORAY(char* p) {
    TObject_Construct(p, func_000E5540(Heap(), 8));
    *(void**)(p + 0x1C) = D_0086D420;
    *(s32*)(p + 0x80) = 0;
    *(char**)p = D_009A5938[0];
    func_0067ECC8(p + 0x20, 0, 0x60);
    return p;
}
