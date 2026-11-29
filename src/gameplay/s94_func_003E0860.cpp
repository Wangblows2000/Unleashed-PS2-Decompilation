#include "common.h"
extern "C" {
void func_003DF230(void* p); void func_003E0B70(void* p); void func_003DFD00(void* p); void func_004673D0(void* p);
void func_003E63E0(void* p); void func_003E6A30(void* p); void func_003E6A40(void* p); void func_003E6C70(void* p);
void func_003E7110(void* p); void func_003E6FF0(void* p); void func_003E75B0(void* p); void func_003E6E90(void* p);
void func_003E4CC0(void* p); void func_003E5AB0(void* p);
}
struct S94O { char pad[0x194]; s32 f194; };
extern "C" void func_003E0860(S94O* self) {
    func_003DF230(self);
    func_003E0B70(self);
    func_003DFD00(self);
    func_004673D0(self);
    if (self->f194) {
        func_003E63E0(self); func_003E6A30(self); func_003E6A40(self); func_003E6C70(self);
        func_003E7110(self); func_003E6FF0(self); func_003E75B0(self); func_003E6E90(self);
    }
    if (self->f194 == 2) func_003E4CC0(self);
    func_003E5AB0(self);
}
