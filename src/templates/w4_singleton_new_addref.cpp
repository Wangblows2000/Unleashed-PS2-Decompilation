// Family template: create-on-first-use singleton with a reference count: if the small-data pointer D_@A1@ is
// null, store `new CC_@A0@` (size @N0@, out-of-line default constructor at @A0@) there; then increment the
// small-data count D_@A2@. Class name is a placeholder (CC_<constructor address>).
// SYMBOL: func_@SELF@
#include "common.h"
struct CC_@A0@ {
    CC_@A0@();
    u8 unk0[@N0@];
};
extern CC_@A0@* D_@A1@;
extern s32 D_@A2@;
extern "C" void func_@SELF@(void) {
    if (!D_@A1@) {
        D_@A1@ = new CC_@A0@;
    }
    D_@A2@++;
}
