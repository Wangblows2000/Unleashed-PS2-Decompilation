/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void TObject_Construct(void);
extern "C" void func_000E5580(void);
extern "C" void func_000E5FA0(void);
extern "C" void func_000E5FD0(void);
extern "C" void func_000E6010(void);
extern "C" void func_000E6060(void);
extern "C" void func_000E6090(void);
extern "C" void func_000E60D0(void);
extern "C" void func_000E60E0(void);
extern "C" void func_000E6100(void);
extern "C" void func_000E6110(void);
extern "C" void func_000E6150(void);
extern "C" void func_000E6190(void);
extern "C" void func_000E61D0(void);
extern "C" void func_000E6220(void);
extern "C" void func_000E6260(void);
extern "C" void func_000E6270(void);
extern "C" void func_000E6280(void);
extern "C" void func_000E6290(void);
extern "C" void CVector_Construct36(void);
extern "C" void CVector_Construct58(void);
extern "C" void CVector_Construct64(void);
extern "C" void CVector_Construct67(void);
extern "C" void func_0041F5B0(void);
#pragma schedule off
extern "C" asm void CCameraChanger_Construct(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal TObject_Construct
    daddu s0, a0, zero
    lui v0, 0x85
    addiu s1, s0, 0x40
    addiu v0, v0, 0x2060
    addiu a0, s1, 0x10
    jal func_000E6290
    sw v0, 0x1C(s0)
    jal func_000E6280
    addiu a0, s1, 0x10
    jal func_000E6270
    addiu a0, s1, 0x10
    jal CVector_Construct36
    addiu a0, s1, 0x10
    jal func_000E6260
    addiu a0, s1, 0x10
    jal func_000E6220
    addiu a0, s1, 0x10
    jal func_000E61D0
    addiu a0, s1, 0x10
    jal func_000E6190
    addiu a0, s1, 0x10
    jal func_000E6150
    addiu a0, s1, 0x10
    jal func_000E6110
    addiu a0, s1, 0x10
    jal func_000E6100
    addiu a0, s1, 0x10
    jal func_000E60E0
    addiu a0, s1, 0x10
    jal func_000E60D0
    addiu a0, s1, 0x10
    jal func_000E6090
    addiu a0, s1, 0x10
    jal func_000E6060
    addiu a0, s1, 0x10
    jal func_000E6010
    addiu a0, s1, 0x10
    jal func_000E5FD0
    addiu a0, s1, 0x10
    jal func_000E5FA0
    addiu a0, s1, 0x10
    addiu s1, s0, 0xA0
    jal func_000E6290
    addiu a0, s1, 0x10
    jal func_000E6280
    addiu a0, s1, 0x10
    jal func_000E6270
    addiu a0, s1, 0x10
    jal CVector_Construct36
    addiu a0, s1, 0x10
    jal func_000E6260
    addiu a0, s1, 0x10
    jal func_000E6220
    addiu a0, s1, 0x10
    jal func_000E61D0
    addiu a0, s1, 0x10
    jal func_000E6190
    addiu a0, s1, 0x10
    jal func_000E6150
    addiu a0, s1, 0x10
    jal func_000E6110
    addiu a0, s1, 0x10
    jal func_000E6100
    addiu a0, s1, 0x10
    jal func_000E60E0
    addiu a0, s1, 0x10
    jal func_000E60D0
    addiu a0, s1, 0x10
    jal func_000E6090
    addiu a0, s1, 0x10
    jal func_000E6060
    addiu a0, s1, 0x10
    jal func_000E6010
    addiu a0, s1, 0x10
    jal func_000E5FD0
    addiu a0, s1, 0x10
    jal func_000E5FA0
    addiu a0, s1, 0x10
    addiu s1, s0, 0x100
    jal func_000E6290
    addiu a0, s1, 0x10
    jal func_000E6280
    addiu a0, s1, 0x10
    jal func_000E6270
    addiu a0, s1, 0x10
    jal CVector_Construct36
    addiu a0, s1, 0x10
    jal func_000E6260
    addiu a0, s1, 0x10
    jal func_000E6220
    addiu a0, s1, 0x10
    jal func_000E61D0
    addiu a0, s1, 0x10
    jal func_000E6190
    addiu a0, s1, 0x10
    jal func_000E6150
    addiu a0, s1, 0x10
    jal func_000E6110
    addiu a0, s1, 0x10
    jal func_000E6100
    addiu a0, s1, 0x10
    jal func_000E60E0
    addiu a0, s1, 0x10
    jal func_000E60D0
    addiu a0, s1, 0x10
    jal func_000E6090
    addiu a0, s1, 0x10
    jal func_000E6060
    addiu a0, s1, 0x10
    jal func_000E6010
    addiu a0, s1, 0x10
    jal func_000E5FD0
    addiu a0, s1, 0x10
    jal func_000E5FA0
    addiu a0, s1, 0x10
    addiu s1, s0, 0x160
    jal func_000E6290
    addiu a0, s1, 0x10
    jal func_000E6280
    addiu a0, s1, 0x10
    jal func_000E6270
    addiu a0, s1, 0x10
    jal CVector_Construct36
    addiu a0, s1, 0x10
    jal func_000E6260
    addiu a0, s1, 0x10
    jal func_000E6220
    addiu a0, s1, 0x10
    jal func_000E61D0
    addiu a0, s1, 0x10
    jal func_000E6190
    addiu a0, s1, 0x10
    jal func_000E6150
    addiu a0, s1, 0x10
    jal func_000E6110
    addiu a0, s1, 0x10
    jal func_000E6100
    addiu a0, s1, 0x10
    jal func_000E60E0
    addiu a0, s1, 0x10
    jal func_000E60D0
    addiu a0, s1, 0x10
    jal func_000E6090
    addiu a0, s1, 0x10
    jal func_000E6060
    addiu a0, s1, 0x10
    jal func_000E6010
    addiu a0, s1, 0x10
    jal func_000E5FD0
    addiu a0, s1, 0x10
    jal func_000E5FA0
    addiu a0, s1, 0x10
    addiu s1, s0, 0x1D0
    jal func_000E6290
    addiu a0, s1, 0x10
    jal func_000E6280
    addiu a0, s1, 0x10
    jal func_000E6270
    addiu a0, s1, 0x10
    jal CVector_Construct36
    addiu a0, s1, 0x10
    jal func_000E6260
    addiu a0, s1, 0x10
    jal func_000E6220
    addiu a0, s1, 0x10
    jal func_000E61D0
    addiu a0, s1, 0x10
    jal func_000E6190
    addiu a0, s1, 0x10
    jal func_000E6150
    addiu a0, s1, 0x10
    jal func_000E6110
    addiu a0, s1, 0x10
    jal func_000E6100
    addiu a0, s1, 0x10
    jal func_000E60E0
    addiu a0, s1, 0x10
    jal func_000E60D0
    addiu a0, s1, 0x10
    jal func_000E6090
    addiu a0, s1, 0x10
    jal func_000E6060
    addiu a0, s1, 0x10
    jal func_000E6010
    addiu a0, s1, 0x10
    jal func_000E5FD0
    addiu a0, s1, 0x10
    jal func_000E5FA0
    addiu a0, s1, 0x10
    sw zero, 0x220(s0)
    addiu a0, s0, 0x230
    jal CVector_Construct58
    sw zero, 0x224(s0)
    addiu s1, s0, 0x360
    jal func_000E6290
    addiu a0, s1, 0x10
    jal func_000E6280
    addiu a0, s1, 0x10
    jal func_000E6270
    addiu a0, s1, 0x10
    jal CVector_Construct36
    addiu a0, s1, 0x10
    jal func_000E6260
    addiu a0, s1, 0x10
    jal func_000E6220
    addiu a0, s1, 0x10
    jal func_000E61D0
    addiu a0, s1, 0x10
    jal func_000E6190
    addiu a0, s1, 0x10
    jal func_000E6150
    addiu a0, s1, 0x10
    jal func_000E6110
    addiu a0, s1, 0x10
    jal func_000E6100
    addiu a0, s1, 0x10
    jal func_000E60E0
    addiu a0, s1, 0x10
    jal func_000E60D0
    addiu a0, s1, 0x10
    jal func_000E6090
    addiu a0, s1, 0x10
    jal func_000E6060
    addiu a0, s1, 0x10
    jal func_000E6010
    addiu a0, s1, 0x10
    jal func_000E5FD0
    addiu a0, s1, 0x10
    jal func_000E5FA0
    addiu a0, s1, 0x10
    jal CVector_Construct64
    addiu a0, s0, 0x3C0
    addiu s1, s0, 0x460
    jal func_000E6290
    addiu a0, s1, 0x10
    jal func_000E6280
    addiu a0, s1, 0x10
    jal func_000E6270
    addiu a0, s1, 0x10
    jal CVector_Construct36
    addiu a0, s1, 0x10
    jal func_000E6260
    addiu a0, s1, 0x10
    jal func_000E6220
    addiu a0, s1, 0x10
    jal func_000E61D0
    addiu a0, s1, 0x10
    jal func_000E6190
    addiu a0, s1, 0x10
    jal func_000E6150
    addiu a0, s1, 0x10
    jal func_000E6110
    addiu a0, s1, 0x10
    jal func_000E6100
    addiu a0, s1, 0x10
    jal func_000E60E0
    addiu a0, s1, 0x10
    jal func_000E60D0
    addiu a0, s1, 0x10
    jal func_000E6090
    addiu a0, s1, 0x10
    jal func_000E6060
    addiu a0, s1, 0x10
    jal func_000E6010
    addiu a0, s1, 0x10
    jal func_000E5FD0
    addiu a0, s1, 0x10
    jal func_000E5FA0
    addiu a0, s1, 0x10
    jal CVector_Construct67
    addiu a0, s0, 0x620
    jal func_0041F5B0
    addiu a0, s0, 0x670
    daddu a0, s0, zero
    jal func_000E5580
    addiu a1, zero, 0x3
    daddu a0, zero, zero
L00290E88:
    sll v0, a0, 1
    addu v0, v0, a0
    sll v0, v0, 2
    addiu a0, a0, 0x1
    addu v1, s0, v0
    sw zero, 0x4B4(v1)
    slti v0, a0, 0x10
    sw zero, 0x4B8(v1)
    bnez v0, L00290E88
    sw zero, 0x4BC(v1)
    daddu a1, zero, zero
    addiu v1, zero, -0x1
L00290EB8:
    sll v0, a1, 2
    addu a0, s0, v0
    addiu a1, a1, 0x1
    sw v1, 0x574(a0)
    slti v0, a1, 0x5
    bnez v0, L00290EB8
    sw v1, 0x588(a0)
    daddu a1, zero, zero
    addiu v1, zero, -0x1
L00290EDC:
    sll v0, a1, 3
    addu a0, s0, v0
    addiu a1, a1, 0x1
    sw v1, 0x59C(a0)
    slti v0, a1, 0x10
    bnez v0, L00290EDC
    sw v1, 0x5A0(a0)
    sw zero, 0x20(s0)
    daddu v0, s0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on
/* CCameraChanger_Construct was func_00290A20 (address 0x00290A20); evidence: analysis/naming/names.csv */
