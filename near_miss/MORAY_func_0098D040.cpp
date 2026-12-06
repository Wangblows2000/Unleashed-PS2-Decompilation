// near miss: 48/56, outer bnez+nop vs bnel lw C80 delay fill; csweep none
#include "common.h"
struct R_002EFB60 {
    char pad0[0x4C];
    f32 f4C;
    f32 f50;
    f32 f54;
};
extern "C" R_002EFB60* func_002EFB60(void);
struct O_0098D040 {
    char pad0[0xA50];
    s32 iA50;
    char padA54[0xC80 - 0xA54];
    s32 iC80;
    char padC84[0xCF8 - 0xC84];
    u32 uCF8;
};
extern "C" u32 func_0098D250(O_0098D040* o);
extern "C" f32 func_0098D040(O_0098D040* o) {
    f32 r = 0.0f;
    u32 x = o->uCF8;
    if (x >= func_0098D250(o)) {
        switch (o->iA50) {
        case 0:
            r = 60.0f * func_002EFB60()->f4C;
            break;
        case 1:
            r = 60.0f * func_002EFB60()->f50;
            break;
        case 2:
            r = 60.0f * func_002EFB60()->f54;
            break;
        }
    }
    if (o->iC80 == 1) {
        r = 0.0f;
    }
    return r;
}
