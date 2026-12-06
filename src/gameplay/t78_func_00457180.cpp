#include "common.h"
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, s32);
extern "C" void func_00539F80(void* obj, void* dtor, void* node);
extern "C" int func_000E5540(void* p, int a);
extern "C" void func_000FD090(void* p);
extern "C" void func_00222DC0(void* p);
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_003457F0 { public: char pad[0xD0]; CC_003457F0(int a); };
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00897CE0[];
static inline void* inst_00457180() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00897CE0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
struct S_00457180 { char m[5][0x2C]; char mDC[0x10]; int aEC, aF0, aF4; CC_003457F0* pF8; int aFC; };
extern "C" S_00457180* func_00457180(S_00457180* self, int a) {
    func_000FD090(self->m[0]);
    func_000FD090(self->m[1]);
    func_000FD090(self->m[2]);
    func_000FD090(self->m[3]);
    func_000FD090(self->m[4]);
    func_00222DC0(self->mDC);
    self->aEC = 0;
    self->aF0 = 0;
    self->aF4 = 0;
    self->pF8 = 0;
    self->aFC = a;
    self->pF8 = new CC_003457F0(func_000E5540(inst_00457180(), 0xD));
    return self;
}
