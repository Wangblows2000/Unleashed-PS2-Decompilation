/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000FDA10(void);
extern "C" void func_0010D300(void);
extern "C" void func_0010D340(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216E60(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void func_003A9B60(void);
extern "C" void func_003AE6E0(void);
extern "C" void func_003AE770(void);
extern "C" void func_003B1650(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DB70(void);
#pragma schedule off
extern "C" asm void func_003A9EC0(void) {
    addiu sp, sp, -0x50
    addiu v0, zero, 0xB
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    lw a1, 0x1C(a1)
    lw v1, 0x50(a0)
    sw a1, 0xA4C(v1)
    lw v1, 0x50(a0)
    lw v1, 0xA4C(v1)
    bne v1, v0, L003AA0F0
    daddu s1, a2, zero
    lui v0, 0x88
    addiu v1, zero, 0x58
    lw a0, -0x850(v0)
    beq a0, v1, L003AA0F0
    nop
    addiu v0, zero, 0x2E
    beq a0, v0, L003AA0F0
    nop
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L003A9F58
    lui a0, 0x88
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    daddu a2, s1, zero
    b L003A9FA8
    daddu a0, s2, zero
L003A9F58:
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L003A9F8C
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    daddu a2, s1, zero
    b L003A9FA4
    nop
L003A9F8C:
    jal func_000FDA10
    daddu a1, zero, zero
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    daddu a2, s1, zero
L003A9FA4:
    daddu a0, s2, zero
L003A9FA8:
    jal func_000FDA10
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    lw v0, 0x18(v0)
    slti v0, v0, 0x20
    bnez v0, L003AA01C
    lw s0, 0x50(s3)
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s0)
    bnel s1, zero, L003A9FFC
    lw a0, 0xC(s0)
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x808
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0xAB0
    addiu v0, s0, 0xAB0
    b L003AA01C
    sw v0, 0x874(s0)
L003A9FFC:
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x818
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0xB54
    addiu v0, s0, 0xB54
    sw v0, 0x874(s0)
L003AA01C:
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x4
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003B1650
    daddu a2, s1, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x5
    lw a0, 0x50(s3)
    jal func_003AE6E0
    daddu a1, v0, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x7
    lw a0, 0x50(s3)
    jal func_003AE770
    daddu a1, v0, zero
    lui v1, 0x88
    addiu a0, zero, 0x58
    lw a1, -0x850(v1)
    beql a1, a0, L003AA08C
    daddu a0, s2, zero
    addiu v1, zero, 0x2E
    bnel a1, v1, L003AA5E4
    ld ra, 0x40(sp)
    daddu a0, s2, zero
L003AA08C:
    jal func_000FDA10
    addiu a1, zero, 0xC
    lw v1, 0x18(v0)
    lw s0, 0x50(s3)
    slti v1, v1, 0x20
    bnez v1, L003AA5E0
    daddu a1, v0, zero
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s0)
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x950
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0xBC0
    addiu a0, s0, 0xBC0
    jal func_00216F00
    sw a0, 0x87C(s0)
    jal func_00217140
    lw a0, 0x87C(s0)
    jal func_00217220
    lw a0, 0x87C(s0)
    b L003AA5E0
    nop
L003AA0F0:
    bnel s1, zero, L003AA368
    lui a0, 0x88
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L003AA130
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    daddu a2, s1, zero
    b L003AA14C
    daddu a0, s2, zero
L003AA130:
    jal func_000FDA10
    daddu a1, zero, zero
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    daddu a2, s1, zero
    daddu a0, s2, zero
L003AA14C:
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a1, v0, zero
    lw v0, 0x18(v0)
    slti v0, v0, 0x20
    bnez v0, L003AA1B0
    lw s0, 0x50(s3)
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s0)
    bnel s1, zero, L003AA1B4
    daddu a0, s2, zero
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x858
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0xA98
    addiu a0, s0, 0xA98
    jal func_00216F00
    sw a0, 0x870(s0)
    jal func_00217140
    lw a0, 0x870(s0)
    jal func_00217220
    lw a0, 0x870(s0)
L003AA1B0:
    daddu a0, s2, zero
L003AA1B4:
    jal func_000FDA10
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    lw v0, 0x18(v0)
    slti v0, v0, 0x20
    bnez v0, L003AA228
    lw s0, 0x50(s3)
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s0)
    bnel s1, zero, L003AA208
    lw a0, 0xC(s0)
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x808
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0xAB0
    addiu v0, s0, 0xAB0
    b L003AA228
    sw v0, 0x874(s0)
L003AA208:
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x818
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0xB54
    addiu v0, s0, 0xB54
    sw v0, 0x874(s0)
L003AA228:
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x4
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003B1650
    daddu a2, s1, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x5
    lw a0, 0x50(s3)
    jal func_003AE6E0
    daddu a1, v0, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x7
    lw a0, 0x50(s3)
    jal func_003AE770
    daddu a1, v0, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x8
    lw v1, 0x18(v0)
    lw s0, 0x50(s3)
    slti v1, v1, 0x20
    bnez v1, L003AA2E0
    daddu a1, v0, zero
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s0)
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x938
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x3A8
    jal func_00216E60
    addiu a0, s0, 0x3A8
    beqz v0, L003AA2E0
    nop
    jal func_00216F00
    addiu a0, s0, 0x3A8
    jal func_00217140
    addiu a0, s0, 0x3A8
    jal func_00217220
    addiu a0, s0, 0x3A8
L003AA2E0:
    lui v1, 0x88
    addiu a0, zero, 0x58
    lw a1, -0x850(v1)
    beql a1, a0, L003AA304
    daddu a0, s2, zero
    addiu v1, zero, 0x2E
    bne a1, v1, L003AA5E0
    nop
    daddu a0, s2, zero
L003AA304:
    jal func_000FDA10
    addiu a1, zero, 0x9
    lw v1, 0x18(v0)
    lw s0, 0x50(s3)
    slti v1, v1, 0x20
    bnez v1, L003AA5E0
    daddu a1, v0, zero
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s0)
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x950
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0xBC0
    addiu a0, s0, 0xBC0
    jal func_00216F00
    sw a0, 0x87C(s0)
    jal func_00217140
    lw a0, 0x87C(s0)
    jal func_00217220
    lw a0, 0x87C(s0)
    b L003AA5E0
    nop
L003AA368:
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L003AA39C
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    daddu a2, s1, zero
    b L003AA3B8
    daddu a0, s2, zero
L003AA39C:
    jal func_000FDA10
    daddu a1, zero, zero
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    daddu a2, s1, zero
    daddu a0, s2, zero
L003AA3B8:
    jal func_000FDA10
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    lw v0, 0x18(v0)
    slti v0, v0, 0x20
    bnez v0, L003AA42C
    lw s0, 0x50(s3)
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s0)
    bnel s1, zero, L003AA40C
    lw a0, 0xC(s0)
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x808
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0xAB0
    addiu v0, s0, 0xAB0
    b L003AA42C
    sw v0, 0x874(s0)
L003AA40C:
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x818
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0xB54
    addiu v0, s0, 0xB54
    sw v0, 0x874(s0)
L003AA42C:
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x4
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003B1650
    daddu a2, s1, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x8
    daddu a1, v0, zero
    lw v0, 0x18(v0)
    slti v0, v0, 0x20
    bnez v0, L003AA4A4
    lw s0, 0x50(s3)
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s0)
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x7F8
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x7C4
    jal func_00216F00
    addiu a0, s0, 0x7C4
    jal func_00217140
    addiu a0, s0, 0x7C4
    jal func_00217220
    addiu a0, s0, 0x7C4
L003AA4A4:
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x5
    lw a0, 0x50(s3)
    jal func_003AE6E0
    daddu a1, v0, zero
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L003AA4F8
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x7
    lw a0, 0x50(s3)
    jal func_003AE770
    daddu a1, v0, zero
    daddu a0, s2, zero
L003AA4F8:
    jal func_000FDA10
    addiu a1, zero, 0x9
    lw v1, 0x18(v0)
    lw s0, 0x50(s3)
    slti v1, v1, 0x20
    bnez v1, L003AA560
    daddu a1, v0, zero
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s0)
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x938
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x3A8
    jal func_00216E60
    addiu a0, s0, 0x3A8
    beqz v0, L003AA560
    nop
    jal func_00216F00
    addiu a0, s0, 0x3A8
    jal func_00217140
    addiu a0, s0, 0x3A8
    jal func_00217220
    addiu a0, s0, 0x3A8
L003AA560:
    lui v1, 0x88
    addiu a0, zero, 0x58
    lw a1, -0x850(v1)
    beql a1, a0, L003AA584
    daddu a0, s2, zero
    addiu v1, zero, 0x2E
    bne a1, v1, L003AA5E0
    nop
    daddu a0, s2, zero
L003AA584:
    jal func_000FDA10
    addiu a1, zero, 0xA
    lw v1, 0x18(v0)
    lw s0, 0x50(s3)
    slti v1, v1, 0x20
    bnez v1, L003AA5E0
    daddu a1, v0, zero
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s0)
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x950
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0xBC0
    addiu a0, s0, 0xBC0
    jal func_00216F00
    sw a0, 0x87C(s0)
    jal func_00217140
    lw a0, 0x87C(s0)
    jal func_00217220
    lw a0, 0x87C(s0)
L003AA5E0:
    ld ra, 0x40(sp)
L003AA5E4:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

