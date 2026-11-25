// Family template (TENTATIVE): byte A0D = 1; func_@A0@(this); func_@A1@(this, 0); byte A11 = 1; words CC0, CC4,
// CC8 = 0; byte A10 = 1; byte A1E = 0; if this->unk9E4 then func_@A2@(this->unk9E4, this). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self);
extern "C" void func_@A1@(void* self, s32 a);
extern "C" void func_@A2@(void* p, void* self);
extern "C" void func_@SELF@(u8* self) {
    self[0xA0D] = 1;
    func_@A0@(self);
    func_@A1@(self, 0);
    self[0xA11] = 1;
    *(u32*)(self + 0xCC0) = 0;
    *(u32*)(self + 0xCC4) = 0;
    *(u32*)(self + 0xCC8) = 0;
    self[0xA10] = 1;
    self[0xA1E] = 0;
    if (*(void**)(self + 0x9E4)) {
        func_@A2@(*(void**)(self + 0x9E4), self);
    }
}
