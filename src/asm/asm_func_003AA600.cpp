/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000FDA10(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216E60(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void func_00364F90(void);
extern "C" void func_0036CE50(void);
extern "C" void func_003A9B60(void);
extern "C" void func_003AC2E0(void);
extern "C" void func_003B1650(void);
#pragma schedule off
extern "C" asm void func_003AA600(void) {
    addiu sp, sp, -0x60
    lui v0, 0x88
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw s1, -0x850(v0)
    jal func_00364F90
    daddu s2, a1, zero
    jal func_0036CE50
    daddu a0, v0, zero
    daddu s0, v0, zero
    lw v1, -0x6324(gp)
    lw v0, 0x1C(s2)
    slt v0, v0, v1
    bnel v0, zero, L003AA6D4
    lw v0, 0x1C(s2)
    addiu a1, v1, -0x1
    jal func_000FDA10
    daddu a0, s2, zero
    daddu a1, v0, zero
    lw v0, 0x18(v0)
    slti v0, v0, 0x20
    bnez v0, L003AA6D0
    lw s4, 0x50(s3)
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s4)
    lw a0, 0xC(s4)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x868
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s4, 0x854
    jal func_00216E60
    addiu a0, s4, 0x854
    beqz v0, L003AA6D0
    nop
    jal func_00216F00
    addiu a0, s4, 0x854
    jal func_00217140
    addiu a0, s4, 0x854
    jal func_00217220
    addiu a0, s4, 0x854
    lbu v0, -0x6328(gp)
    beqz v0, L003AA6D0
    nop
    jal func_003AC2E0
    daddu a0, s4, zero
L003AA6D0:
    lw v0, 0x1C(s2)
L003AA6D4:
    slti v0, v0, 0xD
    bnel v0, zero, L003AA750
    addiu v0, zero, 0x35
    lw a1, -0x6320(gp)
    jal func_000FDA10
    daddu a0, s2, zero
    daddu a1, v0, zero
    lw v0, 0x18(v0)
    slti v0, v0, 0x20
    bnez v0, L003AA74C
    lw s4, 0x50(s3)
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s4)
    lw a0, 0xC(s4)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x938
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s4, 0x3A8
    jal func_00216E60
    addiu a0, s4, 0x3A8
    beqz v0, L003AA74C
    nop
    jal func_00216F00
    addiu a0, s4, 0x3A8
    jal func_00217140
    addiu a0, s4, 0x3A8
    jal func_00217220
    addiu a0, s4, 0x3A8
L003AA74C:
    addiu v0, zero, 0x35
L003AA750:
    bnel s1, v0, L003AA7A4
    daddu a0, s2, zero
    bnez s0, L003AA7A0
    nop
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    addiu a2, zero, 0x1
    daddu a0, s2, zero
    jal func_000FDA10
    daddu a1, zero, zero
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    daddu a2, zero, zero
    b L003AA7DC
    addiu v0, zero, 0x35
L003AA7A0:
    daddu a0, s2, zero
L003AA7A4:
    jal func_000FDA10
    daddu a1, zero, zero
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    daddu a2, zero, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003A9B60
    addiu a2, zero, 0x1
    addiu v0, zero, 0x35
L003AA7DC:
    bnel s1, v0, L003AA840
    daddu a0, s2, zero
    bnez s0, L003AA83C
    nop
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    lw v0, 0x18(v0)
    slti v0, v0, 0x20
    bnez v0, L003AA888
    lw s4, 0x50(s3)
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s4)
    lw a0, 0xC(s4)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x818
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s4, 0xB54
    addiu v0, s4, 0xB54
    b L003AA888
    sw v0, 0x874(s4)
L003AA83C:
    daddu a0, s2, zero
L003AA840:
    jal func_000FDA10
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    lw v0, 0x18(v0)
    slti v0, v0, 0x20
    bnez v0, L003AA888
    lw s4, 0x50(s3)
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(s4)
    lw a0, 0xC(s4)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x818
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s4, 0xB54
    addiu v0, s4, 0xB54
    sw v0, 0x874(s4)
L003AA888:
    addiu v0, zero, 0x35
    bnel s1, v0, L003AA8E0
    daddu a0, s2, zero
    bnez s0, L003AA8DC
    nop
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x5
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003B1650
    addiu a2, zero, 0x1
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x4
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003B1650
    daddu a2, zero, zero
    b L003AA918
    daddu a0, s2, zero
L003AA8DC:
    daddu a0, s2, zero
L003AA8E0:
    jal func_000FDA10
    addiu a1, zero, 0x4
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003B1650
    daddu a2, zero, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x5
    lw a0, 0x50(s3)
    daddu a1, v0, zero
    jal func_003B1650
    addiu a2, zero, 0x1
    daddu a0, s2, zero
L003AA918:
    jal func_000FDA10
    addiu a1, zero, 0x8
    lw v1, 0x18(v0)
    lw s0, 0x50(s3)
    slti v1, v1, 0x20
    bnez v1, L003AA970
    daddu a1, v0, zero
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
L003AA970:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

