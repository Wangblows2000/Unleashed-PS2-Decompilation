/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void DisplayerBase_Destruct(void);
extern "C" void func_000D6BF0(void);
extern "C" void NNTexList_Destruct(void);
extern "C" void func_000DA210(void);
extern "C" void func_000FD0C0(void);
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_0031B510(void);
extern "C" void func_003B7C50(void);
extern "C" void func_00514A70(void);
extern "C" void func_005396D0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CVector_Destruct76(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    beqz s2, L003A7E94
    daddu s1, a1, zero
    lw s0, 0xAE8(s2)
    bltzl s0, L003A77E8
    lw s0, 0xAEC(s2)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003A77B4
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003A77A4
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0xF70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003A77A4:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L003A77B4:
    beqz v1, L003A77E4
    nop
    lbu v0, 0x0(v1)
    beqz v0, L003A77E4
    nop
    lw a0, 0x4(v1)
    beqz a0, L003A77E4
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003A77E4:
    lw s0, 0xAEC(s2)
L003A77E8:
    bltzl s0, L003A787C
    addiu a0, s2, 0xD40
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003A7848
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003A7838
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0xF70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003A7838:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L003A7848:
    beqz v1, L003A7878
    nop
    lbu v0, 0x0(v1)
    beqz v0, L003A7878
    nop
    lw a0, 0x4(v1)
    beqz a0, L003A7878
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003A7878:
    addiu a0, s2, 0xD40
L003A787C:
    jal func_000DA210
    nop
    jal func_000DA210
    addiu a0, s2, 0xD58
    lw v1, 0x588(s2)
    beql v1, zero, L003A78AC
    lw v1, 0x264(s2)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x588(s2)
    lw v1, 0x264(s2)
L003A78AC:
    beql v1, zero, L003A78C8
    lw v1, 0x6C8(s2)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x264(s2)
    lw v1, 0x6C8(s2)
L003A78C8:
    beql v1, zero, L003A78E4
    lw v1, 0x73C(s2)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x6C8(s2)
    lw v1, 0x73C(s2)
L003A78E4:
    beql v1, zero, L003A7900
    lw v1, 0x2DC(s2)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x73C(s2)
    lw v1, 0x2DC(s2)
L003A7900:
    beql v1, zero, L003A791C
    lw v1, 0x2E0(s2)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x2DC(s2)
    lw v1, 0x2E0(s2)
L003A791C:
    beql v1, zero, L003A7938
    lw v1, 0x31C(s2)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x2E0(s2)
    lw v1, 0x31C(s2)
L003A7938:
    beql v1, zero, L003A7954
    lw v1, 0x34C(s2)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x31C(s2)
    lw v1, 0x34C(s2)
L003A7954:
    beql v1, zero, L003A7970
    daddu a0, s2, zero
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x34C(s2)
    daddu a0, s2, zero
L003A7970:
    jal func_00514A70
    nop
    lbu v0, -0x634C(gp)
    beql v0, zero, L003A79A4
    lw s0, 0x7C(s2)
    lw v1, -0x4B2C(gp)
    beqz v1, L003A79A0
    nop
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, -0x4B2C(gp)
L003A79A0:
    lw s0, 0x7C(s2)
L003A79A4:
    beql s0, zero, L003A79F4
    lw a0, 0xA28(s2)
    beql s0, zero, L003A79F0
    sw zero, 0x7C(s2)
    lui a1, 0x10
    addiu a0, s0, 0x18
    addiu a1, a1, -0x2F40
    addiu a2, zero, 0x2C
    jal func_005396D0
    addiu a3, zero, 0x2
    lui a1, 0x21
    daddu a0, s0, zero
    addiu a1, a1, 0x6D00
    addiu a2, zero, 0x18
    jal func_005396D0
    addiu a3, zero, 0x1
    jal func_000D6BF0
    daddu a0, s0, zero
    sw zero, 0x7C(s2)
L003A79F0:
    lw a0, 0xA28(s2)
L003A79F4:
    beql a0, zero, L003A7A1C
    addiu a0, s2, 0xD58
    beql a0, zero, L003A7A18
    sw zero, 0xA28(s2)
    lw t9, 0x10(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
    sw zero, 0xA28(s2)
L003A7A18:
    addiu a0, s2, 0xD58
L003A7A1C:
    jal NNTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xD40
    jal NNTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xBF4
    jal func_0031B510
    addiu a1, zero, -0x1
    addiu v0, s2, 0xA40
    beql v0, zero, L003A7AF0
    addiu a0, s2, 0x8AC
    addiu a0, s2, 0xBC0
    beql a0, zero, L003A7A60
    addiu v0, s2, 0xB24
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu v0, s2, 0xB24
L003A7A60:
    beql v0, zero, L003A7A9C
    addiu v0, s2, 0xA80
    addiu a0, s2, 0xB6C
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xB54
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xB3C
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xB24
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu v0, s2, 0xA80
L003A7A9C:
    beql v0, zero, L003A7AD8
    addiu v0, s2, 0xA60
    addiu a0, s2, 0xAC8
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xAB0
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xA98
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xA80
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu v0, s2, 0xA60
L003A7AD8:
    beqz v0, L003A7AEC
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xA6C(s2)
L003A7AEC:
    addiu a0, s2, 0x8AC
L003A7AF0:
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x880
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x854
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x83C
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x824
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x80C
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x7F4
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x7DC
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x7C4
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x798
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x76C
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x740
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x724
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x6F8
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x6CC
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x6B0
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x684
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x66C
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x640
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x628
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x5FC
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x5E4
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x5B8
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x58C
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x570
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x544
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x518
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x4FC
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x4D0
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x4B8
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x48C
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x474
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x448
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x430
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x404
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x3EC
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x3C0
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x3A8
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x37C
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x350
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x320
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x310
    beql a0, zero, L003A7CF8
    addiu a0, s2, 0x2E4
    beqz a0, L003A7CF4
    nop
    jal func_003B7C50
    daddu a1, zero, zero
L003A7CF4:
    addiu a0, s2, 0x2E4
L003A7CF8:
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x2C0
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x294
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x268
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x24C
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x220
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x208
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x1DC
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x1C4
    jal CSDLIB_RCPtr_CSDLIB_CTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x198
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu v0, s2, 0x90
    beql v0, zero, L003A7DAC
    addiu v0, s2, 0x4
    addiu v0, s2, 0xF0
    beql v0, zero, L003A7D94
    addiu v0, s2, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(s2)
    addiu v0, s2, 0xE0
L003A7D94:
    beqz v0, L003A7DA8
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(s2)
L003A7DA8:
    addiu v0, s2, 0x4
L003A7DAC:
    beql v0, zero, L003A7E80
    dsll32 v0, s1, 16
    addiu v0, s2, 0xC
    beql v0, zero, L003A7E1C
    addiu v0, s2, 0x4
    addiu v0, s2, 0x10
    beqz v0, L003A7E18
    nop
    lw s0, 0x10(s2)
    beqz s0, L003A7E18
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003A7E18
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003A7E18
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003A7E18:
    addiu v0, s2, 0x4
L003A7E1C:
    beqz v0, L003A7E7C
    nop
    addiu v0, s2, 0x8
    beqz v0, L003A7E7C
    nop
    lw s0, 0x8(s2)
    beqz s0, L003A7E7C
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003A7E7C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003A7E7C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003A7E7C:
    dsll32 v0, s1, 16
L003A7E80:
    dsra32 v0, v0, 16
    blezl v0, L003A7E98
    daddu v0, s2, zero
    jal func_000D6BF0
    daddu a0, s2, zero
L003A7E94:
    daddu v0, s2, zero
L003A7E98:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on
/* CVector_Destruct76 was func_003A7730 (address 0x003A7730); evidence: analysis/naming/names.csv */
