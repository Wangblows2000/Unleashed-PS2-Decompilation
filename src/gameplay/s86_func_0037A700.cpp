#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void TMainTask_Destruct();
extern char D_00877120[];
extern char D_00890C70[];
extern char D_00872C48;
extern void* D_00872CD8;
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_CVector_63 { public: char pad[0xB0]; CC_CVector_63(void*, void*); };
static inline void* getS() {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00890C70);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, 0xC);
}
extern "C" CC_CVector_63* func_0037A700(void* a) {
    return new CC_CVector_63(a, getS());
}
