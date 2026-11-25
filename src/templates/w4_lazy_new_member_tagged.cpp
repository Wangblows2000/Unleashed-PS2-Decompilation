// Family template: `func_@A0@(0xDEAD0CAB); if (!this->m) this->m = new CC_@A1@; return 1;` -- lazily
// create a default-constructed object (size @N1@) for the pointer member at this+@N0@, after a call that
// takes the 0xDEAD0CAB marker. Class name is a placeholder (CC_<constructor address>).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u32 tag);
struct CC_@A1@ {
    CC_@A1@();
    u8 unk0[@N1@];
};
extern "C" s32 func_@SELF@(u8* self) {
    func_@A0@(0xDEAD0CAB);
    if (!*(CC_@A1@**)(self + @N0@)) {
        *(CC_@A1@**)(self + @N0@) = new CC_@A1@;
    }
    return 1;
}
