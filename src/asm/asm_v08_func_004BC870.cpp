/* ASM FALLBACK: large function (over 1500 bytes); no C attempt made in this session, asm used under the fallback policy */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_00218A70(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void func_0033F5D0(void);
extern "C" void func_00343A90(void);
extern "C" void func_00345A40(void);
extern "C" void MediaViewer_OpenBaseScenes(void);
extern "C" void func_004AFD90(void);
extern "C" void func_004AFEC0(void);
extern "C" void func_004B08C0(void);
extern "C" void func_004B2160(void);
extern "C" void func_004B59B0(void);
extern "C" void func_004B6000(void);
extern "C" void func_004B7C60(void);
extern "C" void func_004B9780(void);
extern "C" void func_004B9CF0(void);
extern "C" void func_004BD220(void);
extern "C" void func_004BDD20(void);
extern "C" void func_004BDD40(void);
extern "C" void func_00539F80(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_004BC870(void) {
    addiu sp, sp, -0x90
    addiu v0, zero, 0x18B7
    sd ra, 0x50(sp)
    addiu a1, zero, 0x1
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw a0, 0x4(a0)
    mov.s $f20, $f12
    lhu v1, 0x68C(a0)
    beq v1, v0, L004BCE28
    addiu s1, a0, 0x68C
    addiu v0, zero, 0x187D
    beql v1, v0, L004BCB48
    dsll32 v0, a1, 24
    addiu v0, zero, 0x186F
    beql v1, v0, L004BCA2C
    dsll32 v0, a1, 24
    addiu v0, zero, 0x1864
    beql v1, v0, L004BC91C
    dsll32 v0, a1, 24
    beql v1, zero, L004BC8E0
    lhu v0, 0x68A(a0)
    b L004BCE40
    sh zero, 0x0(s1)
L004BC8E0:
    beql v0, zero, L004BC8F8
    lbu v0, 0x61A(a0)
    lbu v0, 0x61B(a0)
    beql v0, zero, L004BCBD0
    lui v1, 0x4270
    lbu v0, 0x61A(a0)
L004BC8F8:
    bnez v0, L004BCBCC
    nop
    jal func_004AFD90
    addiu a1, zero, -0x1
    b L004BC934
    lw v0, 0x4(s3)
L004BC910:
    daddu a1, zero, zero
    sh v0, 0x0(s1)
    dsll32 v0, a1, 24
L004BC91C:
    dsra32 v0, v0, 24
    bnez v0, L004BC930
    nop
    b L004BCE44
    addiu v0, zero, 0x1
L004BC930:
    lw v0, 0x4(s3)
L004BC934:
    jal func_000FD610
    addiu a0, v0, 0x258
    andi v0, v0, 0xFF
    beql v0, zero, L004BC910
    addiu v0, zero, 0x1864
    lw s0, 0x4(s3)
    lw v0, 0x284(s0)
    bnel v0, zero, L004BC9E4
    sb zero, 0x615(s0)
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beqz v0, L004BC9DC
    daddu s2, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L004BC9C0
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L004BC9B0
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, -0x7BD0
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L004BC9B0:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L004BC9C0:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a0, s2, zero
    addiu a1, s0, 0x258
    jal func_0033F5D0
    daddu a2, v0, zero
    daddu s2, v0, zero
L004BC9DC:
    b L004BC9FC
    sw s2, 0x284(s0)
L004BC9E4:
    lw a0, 0x284(s0)
    jal func_00343A90
    daddu a1, zero, zero
    lw a0, 0x284(s0)
    jal func_00345A40
    addiu a1, s0, 0x258
L004BC9FC:
    lw v0, 0x4(s3)
    addiu a1, zero, 0x2F
    addiu a2, zero, 0xB
    addiu a3, zero, 0x1
    daddu t0, zero, zero
    jal func_000FD460
    addiu a0, v0, 0x214
    b L004BCA44
    lw v0, 0x4(s3)
L004BCA20:
    daddu a1, zero, zero
    sh v0, 0x0(s1)
    dsll32 v0, a1, 24
L004BCA2C:
    dsra32 v0, v0, 24
    bnez v0, L004BCA40
    nop
    b L004BCE44
    addiu v0, zero, 0x1
L004BCA40:
    lw v0, 0x4(s3)
L004BCA44:
    jal func_000FD610
    addiu a0, v0, 0x214
    andi v0, v0, 0xFF
    beql v0, zero, L004BCA20
    addiu v0, zero, 0x186F
    lw s0, 0x4(s3)
    addiu s2, s0, 0x17C
    addiu a1, s0, 0x214
    jal LoadNcpFilesFromArchive
    daddu a0, s2, zero
    jal func_000FD190
    addiu a0, s0, 0x214
    lui a1, 0x80
    daddu a0, s2, zero
    jal func_00222FE0
    addiu a1, a1, 0x2FA0
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x240
    jal func_00216F00
    addiu a0, s0, 0x240
    jal func_00217140
    addiu a0, s0, 0x240
    jal func_00217220
    addiu a0, s0, 0x240
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EB8
    addiu a2, a2, 0x2FB8
    jal func_00218A70
    daddu a3, zero, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EA0
    addiu a2, a2, 0x2FB8
    jal func_00218A70
    daddu a3, zero, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EB8
    addiu a2, a2, 0x2FC8
    jal func_00218A70
    daddu a3, zero, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EA0
    addiu a2, a2, 0x2FC8
    jal func_00218A70
    daddu a3, zero, zero
    lw v0, 0x4(s3)
    addiu a1, zero, 0x2A
    addiu a2, zero, 0xB
    addiu a3, zero, 0x1
    daddu t0, zero, zero
    jal func_000FD460
    addiu a0, v0, 0x1A0
    b L004BCB60
    lw v0, 0x4(s3)
L004BCB3C:
    daddu a1, zero, zero
    sh v0, 0x0(s1)
    dsll32 v0, a1, 24
L004BCB48:
    dsra32 v0, v0, 24
    bnez v0, L004BCB5C
    nop
    b L004BCE44
    addiu v0, zero, 0x1
L004BCB5C:
    lw v0, 0x4(s3)
L004BCB60:
    jal func_000FD610
    addiu a0, v0, 0x1A0
    andi v0, v0, 0xFF
    beql v0, zero, L004BCB3C
    addiu v0, zero, 0x187D
    lw s2, 0x4(s3)
    addiu s0, s2, 0x17C
    addiu a1, s2, 0x1A0
    jal LoadNcpFilesFromArchive
    daddu a0, s0, zero
    jal func_000FD190
    addiu a0, s2, 0x1A0
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00222FE0
    addiu a1, a1, 0x2D30
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s2, 0x1CC
    jal func_00216F00
    addiu a0, s2, 0x1CC
    jal func_00217140
    addiu a0, s2, 0x1CC
    jal func_00217220
    addiu a0, s2, 0x1CC
    jal MediaViewer_OpenBaseScenes
    daddu a0, s2, zero
L004BCBCC:
    lui v1, 0x4270
L004BCBD0:
    lw v0, 0x4(s3)
    mtc1 v1, $f0
    nop
    div.s $f0, $f20, $f0
    swc1 $f0, 0x660(v0)
    lw v0, 0x4(s3)
    mtc1 zero, $f0
    lwc1 $f2, 0x660(v0)
    lwc1 $f1, 0x65C(v0)
    add.s $f1, $f1, $f2
    swc1 $f1, 0x65C(v0)
    lw v1, 0x4(s3)
    lwc1 $f1, 0x65C(v1)
    c.lt.s $f1, $f0
    bc1f L004BCC14
    addiu v0, v1, 0x65C
    swc1 $f0, 0x0(v0)
L004BCC14:
    lw v1, 0x4(s3)
    lbu v0, 0x619(v1)
    beql v0, zero, L004BCC4C
    daddu v0, zero, zero
    lwc1 $f1, 0x654(v1)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L004BCC48
    nop
    sb zero, 0x619(v1)
    b L004BCC4C
    daddiu v0, zero, 0x1
L004BCC48:
    daddu v0, zero, zero
L004BCC4C:
    beql v0, zero, L004BCC8C
    lw a0, 0x4(s3)
    lw v1, 0x4(s3)
    lbu v0, 0x60D(v1)
    bnez v0, L004BCC88
    nop
    lh v1, 0x678(v1)
    addiu v0, zero, 0x1
    bne v1, v0, L004BCC88
    nop
    jal func_004BDD20
    nop
    dsll32 a0, v0, 16
    jal func_004BDD40
    dsra32 a0, a0, 16
L004BCC88:
    lw a0, 0x4(s3)
L004BCC8C:
    lh v0, 0x67A(a0)
    bnel v0, zero, L004BCCFC
    lw a0, 0x4(s3)
    lbu v0, 0x61B(a0)
    bnez v0, L004BCCF8
    nop
    lbu v0, 0x622(a0)
    bnez v0, L004BCCF8
    nop
    jal func_004B2160
    nop
    jal func_004B7C60
    lw a0, 0x4(s3)
    lw a0, 0x4(s3)
    lbu v0, 0x611(a0)
    bnel v0, zero, L004BCCE4
    lw v1, 0x4(s3)
    jal func_004B59B0
    nop
    jal func_004B6000
    lw a0, 0x4(s3)
    lw v1, 0x4(s3)
L004BCCE4:
    lbu v0, 0x614(v1)
    bnez v0, L004BCCF8
    nop
    addiu v0, zero, -0x1
    sh v0, 0x66C(v1)
L004BCCF8:
    lw a0, 0x4(s3)
L004BCCFC:
    addiu v1, sp, 0x60
    beqz v1, L004BCD24
    addiu v0, zero, 0x30
L004BCD08:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004BCD08
    nop
L004BCD24:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f0, 0x7010(v0)
    ld a1, 0x7008(v1)
    lui v0, 0x76
    sd a1, 0x60(sp)
    lwc1 $f2, 0x7018(v0)
    lui v1, 0x76
    swc1 $f0, 0x68(sp)
    lwc1 $f1, 0x701C(v1)
    lui v0, 0x76
    lwc1 $f0, 0x7020(v0)
    swc1 $f2, 0x6C(sp)
    lui v1, 0x76
    swc1 $f1, 0x70(sp)
    lui v0, 0x76
    lwc1 $f1, 0x7028(v0)
    swc1 $f0, 0x74(sp)
    lui v0, 0x76
    lwc1 $f0, 0x702C(v0)
    swc1 $f1, 0x78(sp)
    lui v0, 0x76
    lwc1 $f1, 0x7030(v0)
    swc1 $f0, 0x7C(sp)
    lwc1 $f0, 0x7038(v1)
    swc1 $f1, 0x80(sp)
    lui v0, 0x76
    lwc1 $f1, 0x703C(v0)
    swc1 $f0, 0x84(sp)
    lui v0, 0x76
    lwc1 $f0, 0x7040(v0)
    swc1 $f1, 0x88(sp)
    swc1 $f0, 0x8C(sp)
    lh v1, 0x678(a0)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x60
    jal func_004B08C0
    lw a0, 0x4(s3)
    jal func_004BD220
    lw a0, 0x4(s3)
    jal func_004AFEC0
    lw a0, 0x4(s3)
    jal func_004B9CF0
    lw a0, 0x4(s3)
    jal func_004B9780
    lw a0, 0x4(s3)
    lw v1, 0x4(s3)
    lbu v0, 0x618(v1)
    beql v0, zero, L004BCE20
    addiu v0, zero, 0x18B7
    lwc1 $f1, 0x654(v1)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L004BCE1C
    nop
    sb zero, 0x618(v1)
L004BCE1C:
    addiu v0, zero, 0x18B7
L004BCE20:
    daddu a1, zero, zero
    sh v0, 0x0(s1)
L004BCE28:
    dsll32 v0, a1, 24
    dsra32 v0, v0, 24
    bnez v0, L004BCBCC
    nop
    b L004BCE44
    addiu v0, zero, 0x1
L004BCE40:
    addiu v0, zero, 0x3
L004BCE44:
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

