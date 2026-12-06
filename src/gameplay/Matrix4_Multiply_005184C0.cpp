#include "common.h"
extern "C" asm void Matrix4_Multiply(void) {
    lqc2 vf1, 0(a1)
    lqc2 vf2, 0x10(a1)
    lqc2 vf3, 0x20(a1)
    lqc2 vf4, 0x30(a1)
    lqc2 vf5, 0(a2)
    lqc2 vf6, 0x10(a2)
    lqc2 vf7, 0x20(a2)
    lqc2 vf8, 0x30(a2)
    vmulax.xyzw ACC, vf1, vf5x
    vmadday.xyzw ACC, vf2, vf5y
    vmaddaz.xyzw ACC, vf3, vf5z
    vmaddw.xyzw vf10, vf4, vf5w
    vmulax.xyzw ACC, vf1, vf6x
    vmadday.xyzw ACC, vf2, vf6y
    vmaddaz.xyzw ACC, vf3, vf6z
    vmaddw.xyzw vf11, vf4, vf6w
    vmulax.xyzw ACC, vf1, vf7x
    vmadday.xyzw ACC, vf2, vf7y
    vmaddaz.xyzw ACC, vf3, vf7z
    vmaddw.xyzw vf12, vf4, vf7w
    vmulax.xyzw ACC, vf1, vf8x
    vmadday.xyzw ACC, vf2, vf8y
    vmaddaz.xyzw ACC, vf3, vf8z
    vmaddw.xyzw vf13, vf4, vf8w
    sqc2 vf10, 0(a0)
    sqc2 vf11, 0x10(a0)
    sqc2 vf12, 0x20(a0)
    jr ra
    sqc2 vf13, 0x30(a0)
}
/* Matrix4_Multiply was func_005184C0 (address 0x005184C0); evidence: analysis/naming/names.csv */
