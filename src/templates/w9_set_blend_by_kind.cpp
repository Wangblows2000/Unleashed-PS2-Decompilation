// Family template (TENTATIVE): this->unk@N0@ = 0.5f; func_@A0@(this->unk@N1@, 7); this->unk@N2@ = 1; then by kind:
// 7 or 8: unk@N0@ = 0.25f; 3: unk@N2@ = 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* obj, s32 a);
extern "C" void func_@SELF@(u8* self, s32 kind) {
    *(f32*)(self + @N0@) = 0.5f;
    func_@A0@(*(void**)(self + @N1@), 7);
    *(u32*)(self + @N2@) = 1;
    switch (kind) {
    case 3:
        *(u32*)(self + @N2@) = 0;
        break;
    case 8:
        *(f32*)(self + @N0@) = 0.25f;
        break;
    case 7:
        *(f32*)(self + @N0@) = 0.25f;
        break;
    }
}
