#include "common.h"
extern "C" char D_00877120[];
extern "C" char D_00898500[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void func_0031B570(void*, int);
extern "C" void func_000FD090(void*);
extern "C" void func_00222DC0(void*);
class CC_003457F0 { public: char pad[0xD0]; CC_003457F0(void*); };
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void* func_000E5540(void*, int);
inline void* getS() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00898500);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* func_004C0AE0(char* self, int a) {
    func_0031B570(self, a);
    func_000FD090(self + 4);
    func_000FD090(self + 0x30);
    func_000FD090(self + 0x5C);
    func_000FD090(self + 0x88);
    *(s32*)(self + 0xB4) = 0;
    func_00222DC0(self + 0xB8);
    *(s32*)(self + 0xC8) = 0;
    *(s32*)(self + 0xCC) = 0;
    *(s32*)(self + 0xDC) = a;
    *(void**)(self + 0xB4) = new CC_003457F0(func_000E5540(getS(), 0xD));
    return self;
}
