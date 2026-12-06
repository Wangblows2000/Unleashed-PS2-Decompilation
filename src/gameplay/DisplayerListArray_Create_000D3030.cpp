#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" u8 D_0084A1E0[];
extern "C" u8 D_0084A1C0[];
extern "C" u8 D_007A63B0[];
extern u32 D_00870990;
extern "C" void DisplayerListArray_Create(u32* self) {
    HeapStack_Push(1);
    u32 i = 0;
    goto test;
    body:
    {
        if (!self[i]) {
            volatile u32* w = (volatile u32*)func_000D6BD0(0x24);
            if (w) {
                w[6] = (u32)D_0084A1E0;
                w[0] = D_00870990;
                w[1] = 0;
                w[2] = 1000;
                w[4] = 0;
                w[3] = 0;
                w[5] = 0;
                w[6] = (u32)D_0084A1C0;
                w[0] = (u32)D_007A63B0;
                w[7] = 0;
                w[8] = 0;
            }
            self[i] = (u32)w;
        }
        i++;
    }
    test:
    if (i < 0x12) goto body;
    HeapStack_Pop();
}
/* DisplayerListArray_Create was func_000D3030 (address 0x000D3030); evidence: analysis/naming/names.csv */
