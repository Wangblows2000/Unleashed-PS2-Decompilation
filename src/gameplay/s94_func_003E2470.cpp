#include "common.h"
extern "C" {
void* func_00364F90(); void func_00365470(void* a, s32 b); void func_003AEBB0(void* p);
void func_002178B0(void* p, void* q); void func_003432D0(void* p); void func_004679A0(void* p); void func_003E1200(void* p);
}
extern u8 D_00871F40; extern u8 D_007F4BF8[];
struct S94O { char pad[0x2DC]; void* f2DC; void* f2E0; char pad2[0x644]; volatile u8 f928; char pad3[3]; };
extern "C" void func_003E2470(u8* p) {
    S94O* self = (S94O*)p;
    func_00365470(func_00364F90(), 0x24);
    if (D_00871F40) {
        func_003AEBB0(self);
    } else {
        func_002178B0(p + 0x570, D_007F4BF8);
    }
    func_003432D0(self->f2DC);
    func_003432D0(self->f2E0);
    func_004679A0(self);
    func_003E1200(self);
    self->f928 = 0;
    if (self->f928) {
        *(s32*)(p + 0x924) += 1;
    } else {
        *(s32*)(p + 0x924) -= 1;
    }
}
