#include "common.h"
extern "C" void* func_000D6BD0(int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct CC_CStageDisplay { CC_CStageDisplay(void*); char pad[0x9B8]; };
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern char D_00877120[];
extern char D_0087F8E0[];
extern void* D_00872CD8;
extern char D_00872C48;
static inline void* get() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_0087F8E0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" CC_CStageDisplay* CStageDisplay_Create() {
    return new CC_CStageDisplay(func_000E5540(get(), 6));
}
/* CStageDisplay_Create was func_001101F0 (address 0x001101F0); evidence: analysis/naming/names.csv */
