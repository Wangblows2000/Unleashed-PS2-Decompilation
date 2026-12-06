/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_001ED9C0(void);
extern "C" void func_00216E60(void);
extern "C" void func_00217530(void);
extern "C" void func_002178B0(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C1020(void);
extern "C" void func_002C2290(void);
extern "C" void func_002C2320(void);
extern "C" void func_002C2510(void);
extern "C" void func_003457F0(void);
extern "C" void func_00345A40(void);
extern "C" void func_00364F90(void);
extern "C" void func_00367270(void);
extern "C" void func_00367400(void);
extern "C" void func_003689C0(void);
extern "C" void func_0036CE50(void);
extern "C" void func_0036D030(void);
extern "C" void func_0036D190(void);
extern "C" void func_00370F60(void);
extern "C" void func_00370F70(void);
extern "C" void func_00370F80(void);
extern "C" void func_003ADEE0(void);
extern "C" void func_003ADF30(void);
extern "C" void func_003ADFA0(void);
extern "C" void func_003AEBA0(void);
extern "C" void func_003AEBB0(void);
extern "C" void func_003B2F80(void);
extern "C" void func_003B2FE0(void);
extern "C" void func_003B3050(void);
extern "C" void func_003E4880(void);
extern "C" void func_003E4940(void);
extern "C" void func_003E4AA0(void);
extern "C" void Mainframe_PlayAnimation(void);
extern "C" void func_003E7FD0(void);
extern "C" void func_003E8700(void);
extern "C" void func_003E8750(void);
extern "C" void func_003E87A0(void);
extern "C" void func_003E87F0(void);
extern "C" void func_003E8840(void);
extern "C" void func_003E88A0(void);
extern "C" void func_00463370(void);
extern "C" void func_00463390(void);
extern "C" void func_00467F20(void);
extern "C" void func_00467FB0(void);
extern "C" void func_00468340(void);
extern "C" void func_00468560(void);
extern "C" void func_00468700(void);
extern "C" void func_00468C30(void);
extern "C" void func_00469880(void);
extern "C" void func_004699A0(void);
extern "C" void func_0046E0E0(void);
extern "C" void func_0046E630(void);
extern "C" void func_0046E750(void);
extern "C" void func_0046EA90(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void func_0046EDC0(void) {
    addiu sp, sp, -0xA0
    addiu v0, zero, 0xF15
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lhu v1, 0x14(a0)
    daddu s0, a0, zero
    beq v1, v0, L0046F790
    addiu a0, zero, 0x1
    addiu v0, zero, 0xEF4
    beql v1, v0, L0046F5A0
    dsll32 v0, a0, 24
    addiu v0, zero, 0xECB
    beql v1, v0, L0046F528
    dsll32 v0, a0, 24
    addiu v0, zero, 0xEB1
    beql v1, v0, L0046F3C4
    dsll32 v0, a0, 24
    addiu v0, zero, 0xE88
    beql v1, v0, L0046F1A0
    dsll32 v0, a0, 24
    addiu v0, zero, 0xE87
    beql v1, v0, L0046F164
    dsll32 v0, a0, 24
    addiu v0, zero, 0xE34
    beql v1, v0, L0046EF48
    dsll32 v0, a0, 24
    beqz v1, L0046EE44
    nop
    b L0046F7A8
    sh zero, 0x14(s0)
L0046EE44:
    jal func_00364F90
    nop
    jal func_00370F70
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beql v0, v1, L0046EF3C
    addiu v0, zero, 0xE34
    jal func_00364F90
    nop
    jal func_00370F80
    daddu a0, v0, zero
    lui a1, 0x76
    addiu a0, sp, 0x60
    addiu a1, a1, 0x6280
    addiu v1, zero, 0x7
L0046EE80:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L0046EE80
    nop
    jal func_00364F90
    nop
    jal func_003689C0
    daddu a0, v0, zero
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_00364F90
    lw s2, 0x60(v0)
    jal func_0036CE50
    daddu a0, v0, zero
    bnel v0, zero, L0046EED0
    addiu s1, zero, 0x1
    daddu s1, zero, zero
L0046EED0:
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0046EF28
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0046EF18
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
    addiu a2, a2, 0x7EA0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0046EF18:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0046EF28:
    daddu a1, s2, zero
    lw a0, 0x8(v0)
    jal func_002C1020
    daddu a2, s1, zero
    addiu v0, zero, 0xE34
L0046EF3C:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L0046EF48:
    dsra32 v0, v0, 24
    bnez v0, L0046EF5C
    nop
    b L0046F7AC
    addiu v0, zero, 0x1
L0046EF5C:
    jal func_00364F90
    nop
    jal func_00370F70
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beql v0, v1, L0046EFDC
    daddu a0, s0, zero
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0046EFD0
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0046EFC0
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
    addiu a2, a2, 0x7EA0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0046EFC0:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0046EFD0:
    jal func_002C2290
    lw a0, 0x8(v0)
    daddu a0, s0, zero
L0046EFDC:
    jal func_003AEBB0
    nop
    lbu v0, 0x2D(s0)
    daddu s3, zero, zero
    daddu s2, zero, zero
    dsll32 v0, v0, 30
    dsrl32 v0, v0, 31
    beqz v0, L0046F010
    daddu s1, zero, zero
    lw s2, 0x54(s0)
    lw s1, 0x4C(s0)
    b L0046F068
    lw s3, 0x58(s0)
L0046F010:
    jal func_001ED9C0
    lw a0, -0x5028(gp)
    jal func_00463390
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L0046F06C
    lw a0, -0x5028(gp)
    jal func_001ED9C0
    lw a0, -0x5028(gp)
    daddu a0, v0, zero
    jal func_00463370
    daddu a1, zero, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00367270
    addiu a1, zero, 0x2
    beqz v0, L0046F068
    nop
    addiu s1, zero, 0x6
    addiu s3, zero, 0x1
    addiu s2, zero, -0x1
L0046F068:
    lw a0, -0x5028(gp)
L0046F06C:
    jal func_001ED9C0
    nop
    jal func_00463390
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beq v0, v1, L0046F0C8
    nop
    addiu v1, zero, 0x3
    beq v0, v1, L0046F09C
    nop
    b L0046F0F4
    lw a0, -0x5028(gp)
L0046F09C:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00367270
    addiu a1, zero, 0x9
    beqz v0, L0046F0F0
    nop
    addiu s1, zero, 0x8
    addiu s3, zero, 0x3
    b L0046F0F0
    addiu s2, zero, -0x1
L0046F0C8:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00367270
    addiu a1, zero, 0xA
    beqz v0, L0046F0F0
    nop
    addiu s1, zero, 0x7
    addiu s3, zero, 0x2
    addiu s2, zero, -0x1
L0046F0F0:
    lw a0, -0x5028(gp)
L0046F0F4:
    jal func_001ED9C0
    nop
    daddu a0, v0, zero
    jal func_00463370
    daddu a1, zero, zero
    addiu a0, s0, 0x2C
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x50
    sw s1, 0x4C(s0)
    addiu v0, zero, -0x1
    sw s2, 0x54(s0)
    addiu a0, s0, 0x3EC
    sw s3, 0x58(s0)
    sw v0, 0x30(s0)
    jal func_00216E60
    sw v0, 0x34(s0)
    bnel v0, zero, L0046F274
    daddu a0, s0, zero
    jal func_003E8700
    daddu a0, s0, zero
    jal func_003E8750
    daddu a0, s0, zero
    b L0046F17C
    daddu a0, s0, zero
L0046F158:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L0046F164:
    dsra32 v0, v0, 24
    bnez v0, L0046F178
    nop
    b L0046F7AC
    addiu v0, zero, 0x1
L0046F178:
    daddu a0, s0, zero
L0046F17C:
    jal func_003E87A0
    nop
    beql v0, zero, L0046F158
    addiu v0, zero, 0xE87
    b L0046F1B8
    daddu a0, s0, zero
L0046F194:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L0046F1A0:
    dsra32 v0, v0, 24
    bnez v0, L0046F1B4
    nop
    b L0046F7AC
    addiu v0, zero, 0x1
L0046F1B4:
    daddu a0, s0, zero
L0046F1B8:
    jal func_003E87F0
    nop
    beql v0, zero, L0046F194
    addiu v0, zero, 0xE88
    daddu a0, s0, zero
    jal func_003E88A0
    addiu a1, s0, 0x3C0
    daddu a0, s0, zero
    jal func_003E8840
    addiu a1, s0, 0x404
    jal func_0046E630
    daddu a0, s0, zero
    daddu s1, v0, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x430
    addiu a1, a1, -0x32B0
    addiu a2, a2, -0x30B8
    jal func_00218A70
    daddu a3, s1, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x430
    addiu a1, a1, -0x3290
    addiu a2, a2, -0x30B8
    jal func_00218A70
    daddu a3, s1, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x430
    addiu a1, a1, -0x32B0
    addiu a2, a2, -0x30A8
    jal func_00218A70
    daddu a3, s1, zero
    lui a1, 0x80
    lui a2, 0x80
    daddu a3, s1, zero
    addiu a0, s0, 0x430
    addiu a1, a1, -0x3290
    jal func_00218A70
    addiu a2, a2, -0x30A8
    jal func_003E4940
    daddu a0, s0, zero
    jal func_003E4AA0
    daddu a0, s0, zero
    b L0046F328
    daddu a0, s0, zero
L0046F274:
    jal func_0046E630
    nop
    daddu s1, v0, zero
    jal func_0046E750
    daddu a0, s0, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x430
    addiu a1, a1, -0x32B0
    addiu a2, a2, -0x30B8
    jal func_00218A70
    daddu a3, s1, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x430
    addiu a1, a1, -0x3290
    addiu a2, a2, -0x30B8
    jal func_00218A70
    daddu a3, s1, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x430
    addiu a1, a1, -0x32B0
    addiu a2, a2, -0x30A8
    jal func_00218A70
    daddu a3, s1, zero
    lui a1, 0x80
    lui a2, 0x80
    daddu a3, s1, zero
    addiu a0, s0, 0x430
    addiu a1, a1, -0x3290
    jal func_00218A70
    addiu a2, a2, -0x30A8
    lbu v0, -0x47A8(gp)
    beqz v0, L0046F324
    nop
    lui a1, 0x80
    daddu a0, s0, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, -0x32A0
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_003E4880
    addiu a1, a1, -0x32A0
L0046F324:
    daddu a0, s0, zero
L0046F328:
    jal func_003E7FD0
    nop
    daddu a0, s0, zero
    jal func_00467F20
    addiu a1, zero, 0x3E7
    daddu a0, s0, zero
    jal func_00467FB0
    addiu a1, zero, 0x3E7
    lbu v0, -0x47DC(gp)
    bnel v0, zero, L0046F398
    addiu a0, s0, 0x24C
    lui a1, 0x80
    addiu a0, s0, 0x430
    jal func_002178B0
    addiu a1, a1, -0x3070
    lui a1, 0x80
    addiu a0, s0, 0x430
    jal func_002178B0
    addiu a1, a1, -0x3050
    lui a1, 0x80
    addiu a0, s0, 0x430
    jal func_002178B0
    addiu a1, a1, -0x3030
    lui a1, 0x80
    addiu a0, s0, 0x430
    jal func_002178B0
    addiu a1, a1, -0x3010
    addiu a0, s0, 0x24C
L0046F398:
    jal func_00216E60
    nop
    bnez v0, L0046F424
    nop
    jal func_00468340
    daddu a0, s0, zero
    b L0046F3DC
    addiu a0, s0, 0x220
L0046F3B8:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L0046F3C4:
    dsra32 v0, v0, 24
    bnez v0, L0046F3D8
    nop
    b L0046F7AC
    addiu v0, zero, 0x1
L0046F3D8:
    addiu a0, s0, 0x220
L0046F3DC:
    jal func_000FD610
    nop
    beql v0, zero, L0046F408
    daddu v0, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x220
    beqz v0, L0046F404
    nop
    b L0046F408
    daddiu v0, zero, 0x1
L0046F404:
    daddu v0, zero, zero
L0046F408:
    beql v0, zero, L0046F3B8
    addiu v0, zero, 0xEB1
    daddu a0, s0, zero
    jal func_00468C30
    addiu a1, s0, 0x220
    jal func_000FD190
    addiu a0, s0, 0x220
L0046F424:
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x98
    addiu a1, s0, 0x24C
    addiu a2, a2, -0x3378
    addiu a3, a3, -0x3458
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    jal func_00469880
    daddu a0, s0, zero
    jal func_0046EA90
    daddu a0, s0, zero
    jal func_00364F90
    nop
    jal func_00370F70
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beq v0, v1, L0046F4FC
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0046F4E0
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0046F4D0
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
    addiu a2, a2, 0x7EA0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0046F4D0:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0046F4E0:
    jal func_002C2320
    lw a0, 0x8(v0)
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00370F60
    addiu a1, zero, 0x2
L0046F4FC:
    jal func_00364F90
    nop
    jal func_0036D030
    daddu a0, v0, zero
    jal func_003ADF30
    daddu a0, s0, zero
    b L0046F540
    daddu a0, s0, zero
L0046F51C:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L0046F528:
    dsra32 v0, v0, 24
    bnez v0, L0046F53C
    nop
    b L0046F7AC
    addiu v0, zero, 0x1
L0046F53C:
    daddu a0, s0, zero
L0046F540:
    jal func_003ADEE0
    nop
    beql v0, zero, L0046F51C
    addiu v0, zero, 0xECB
    jal func_003ADFA0
    daddu a0, s0, zero
    jal func_00364F90
    nop
    jal func_00367400
    daddu a0, v0, zero
    addiu v1, zero, 0x3
    bnel v0, v1, L0046F62C
    daddu a0, s0, zero
    jal func_00216E60
    addiu a0, s0, 0x2C0
    bnez v0, L0046F614
    nop
    jal func_003B2F80
    daddu a0, s0, zero
    b L0046F5B8
    daddu a0, s0, zero
L0046F594:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L0046F5A0:
    dsra32 v0, v0, 24
    bnez v0, L0046F5B4
    nop
    b L0046F7AC
    addiu v0, zero, 0x1
L0046F5B4:
    daddu a0, s0, zero
L0046F5B8:
    jal func_003B2FE0
    nop
    beql v0, zero, L0046F594
    addiu v0, zero, 0xEF4
    daddu a0, s0, zero
    jal func_003B3050
    addiu a1, s0, 0x294
    lw v0, 0x264(s0)
    bnel v0, zero, L0046F604
    lw a0, 0x264(s0)
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beql v0, zero, L0046F600
    sw v0, 0x264(s0)
    lw a1, 0x0(s0)
    jal func_003457F0
    daddu a0, v0, zero
    sw v0, 0x264(s0)
L0046F600:
    lw a0, 0x264(s0)
L0046F604:
    jal func_00345A40
    addiu a1, s0, 0x268
    jal func_000FD190
    addiu a0, s0, 0x294
L0046F614:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036D190
    addiu a1, zero, 0x1
    daddu a0, s0, zero
L0046F62C:
    jal func_003AEBA0
    nop
    lbu v0, -0x5BD0(gp)
L0046F638:
    beql v0, zero, L0046F694
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00367270
    addiu a1, zero, 0x2
    addiu v1, zero, 0x2
    bne v0, v1, L0046F668
    nop
    jal func_00468560
    daddu a0, s0, zero
L0046F668:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00367270
    addiu a1, zero, 0x9
    addiu v1, zero, 0x2
    bne v0, v1, L0046F690
    nop
    jal func_00468700
    daddu a0, s0, zero
L0046F690:
    daddu a0, s0, zero
L0046F694:
    jal func_0046E0E0
    nop
    lw v1, 0x58(s0)
    addiu v0, zero, 0x5
    bnel v1, v0, L0046F77C
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    lwc1 $f0, 0x5D30(v1)
    daddu s1, zero, zero
    lwc1 $f2, 0x5D34(v0)
    lui v1, 0x76
    swc1 $f0, 0x50(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5D38(v1)
    swc1 $f2, 0x54(sp)
    lwc1 $f0, 0x5D3C(v0)
    swc1 $f1, 0x58(sp)
    b L0046F764
    swc1 $f0, 0x5C(sp)
L0046F6E4:
    addiu a0, s0, 0x24C
    jal func_00217530
    addiu a1, a1, -0x3360
    beql v0, zero, L0046F764
    addiu s1, s1, 0x1
    lw a3, 0x50(sp)
    lui a2, 0x80
    addiu a0, sp, 0x90
    addiu a1, s0, 0x24C
    addiu a2, a2, -0x3360
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    lw a3, 0x50(sp)
    lui a2, 0x80
    addiu a0, sp, 0x88
    addiu a1, s0, 0x24C
    addiu a2, a2, -0x3350
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    addiu s1, s1, 0x1
L0046F764:
    sll v0, s1, 2
    addu v0, v0, sp
    lw a2, 0x50(v0)
    bnel a2, zero, L0046F6E4
    lui a1, 0x80
    daddu a0, s0, zero
L0046F77C:
    jal func_004699A0
    nop
    addiu v0, zero, 0xF15
    daddu a0, zero, zero
    sh v0, 0x14(s0)
L0046F790:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L0046F638
    lbu v0, -0x5BD0(gp)
    b L0046F7AC
    addiu v0, zero, 0x1
L0046F7A8:
    addiu v0, zero, 0x3
L0046F7AC:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

