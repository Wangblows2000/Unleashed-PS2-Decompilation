/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void CPlayerSpeedContext_Destruct(void);
extern "C" void func_001CFF70(void);
extern "C" void CVector_Destruct27(void);
extern "C" void func_001D18B0(void);
extern "C" void func_001D1970(void);
extern "C" void func_001E7490(void);
extern "C" void func_001E9F30(void);
extern "C" void func_001EA0E0(void);
#pragma schedule off
extern "C" asm void CSonicContext_Destruct(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz s1, L001D0D40
    daddu s0, a1, zero
    lui v0, 0x85
    addiu v0, v0, -0x1280
    jal func_001D18B0
    sw v0, 0x0(s1)
    jal func_001D1970
    daddu a0, s1, zero
    jal func_001E7490
    daddu a0, s1, zero
    addiu v0, s1, 0x1290
    beql v0, zero, L001D039C
    addiu v0, s1, 0x1280
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x129C(s1)
    addiu v0, s1, 0x1280
L001D039C:
    beql v0, zero, L001D03B4
    addiu v0, s1, 0x1270
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x128C(s1)
    addiu v0, s1, 0x1270
L001D03B4:
    beql v0, zero, L001D03CC
    addiu v0, s1, 0x1230
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x127C(s1)
    addiu v0, s1, 0x1230
L001D03CC:
    beql v0, zero, L001D03F0
    addiu v0, s1, 0x1220
    addiu v0, s1, 0x1240
    beqz v0, L001D03EC
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x124C(s1)
L001D03EC:
    addiu v0, s1, 0x1220
L001D03F0:
    beql v0, zero, L001D0408
    addiu v0, s1, 0x1210
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x122C(s1)
    addiu v0, s1, 0x1210
L001D0408:
    beql v0, zero, L001D0420
    addiu v0, s1, 0x1200
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x121C(s1)
    addiu v0, s1, 0x1200
L001D0420:
    beql v0, zero, L001D0438
    addiu v0, s1, 0x1130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x120C(s1)
    addiu v0, s1, 0x1130
L001D0438:
    beql v0, zero, L001D045C
    addiu v0, s1, 0x10A0
    addiu a0, s1, 0x11B0
    jal func_001CFF70
    addiu a1, zero, -0x1
    addiu a0, s1, 0x1130
    jal CVector_Destruct27
    addiu a1, zero, -0x1
    addiu v0, s1, 0x10A0
L001D045C:
    beql v0, zero, L001D0474
    addiu v0, s1, 0x1090
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10AC(s1)
    addiu v0, s1, 0x1090
L001D0474:
    beql v0, zero, L001D048C
    addiu v0, s1, 0x1070
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x109C(s1)
    addiu v0, s1, 0x1070
L001D048C:
    beql v0, zero, L001D04F0
    addiu v0, s1, 0x1028
    addiu v0, s1, 0x1074
    beqz v0, L001D04EC
    nop
    lw s2, 0x1074(s1)
    beqz s2, L001D04EC
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D04EC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D04EC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D04EC:
    addiu v0, s1, 0x1028
L001D04F0:
    beql v0, zero, L001D0554
    addiu v0, s1, 0x1020
    addiu v0, s1, 0x102C
    beqz v0, L001D0550
    nop
    lw s2, 0x102C(s1)
    beqz s2, L001D0550
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0550
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0550
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0550:
    addiu v0, s1, 0x1020
L001D0554:
    beql v0, zero, L001D05B8
    addiu v0, s1, 0x1018
    addiu v0, s1, 0x1024
    beqz v0, L001D05B4
    nop
    lw s2, 0x1024(s1)
    beqz s2, L001D05B4
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D05B4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D05B4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D05B4:
    addiu v0, s1, 0x1018
L001D05B8:
    beql v0, zero, L001D061C
    addiu v0, s1, 0x1010
    addiu v0, s1, 0x101C
    beqz v0, L001D0618
    nop
    lw s2, 0x101C(s1)
    beqz s2, L001D0618
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0618
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0618
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0618:
    addiu v0, s1, 0x1010
L001D061C:
    beql v0, zero, L001D0680
    addiu a1, s1, 0x1000
    addiu v0, s1, 0x1014
    beqz v0, L001D067C
    nop
    lw s2, 0x1014(s1)
    beqz s2, L001D067C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D067C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D067C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D067C:
    addiu a1, s1, 0x1000
L001D0680:
    beql a1, zero, L001D06BC
    addiu v0, s1, 0xFA0
    beqz a1, L001D06B8
    nop
    beqz a1, L001D06B8
    nop
    addiu v0, s1, 0x1004
    addiu a0, sp, 0x4C
    sw v0, 0x44(sp)
    addiu a2, sp, 0x48
    lw v0, 0x1008(s1)
    addiu a3, sp, 0x44
    jal func_001E9F30
    sw v0, 0x48(sp)
L001D06B8:
    addiu v0, s1, 0xFA0
L001D06BC:
    beql v0, zero, L001D06D4
    addiu a0, s1, 0xF80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFAC(s1)
    addiu a0, s1, 0xF80
L001D06D4:
    beql a0, zero, L001D06FC
    addiu v0, s1, 0xEE0
    beqz a0, L001D06F8
    nop
    lw a1, 0xF84(s1)
    beqz a1, L001D06F8
    nop
    jal func_001EA0E0
    nop
L001D06F8:
    addiu v0, s1, 0xEE0
L001D06FC:
    beql v0, zero, L001D0720
    addiu v0, s1, 0xEC0
    addiu v0, s1, 0xEF0
    beqz v0, L001D071C
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEFC(s1)
L001D071C:
    addiu v0, s1, 0xEC0
L001D0720:
    beql v0, zero, L001D0744
    addiu v0, s1, 0xEB0
    addiu v0, s1, 0xED0
    beqz v0, L001D0740
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEDC(s1)
L001D0740:
    addiu v0, s1, 0xEB0
L001D0744:
    beql v0, zero, L001D07A8
    addiu v0, s1, 0xEA8
    addiu v0, s1, 0xEB4
    beqz v0, L001D07A4
    nop
    lw s2, 0xEB4(s1)
    beqz s2, L001D07A4
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D07A4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D07A4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D07A4:
    addiu v0, s1, 0xEA8
L001D07A8:
    beql v0, zero, L001D080C
    addiu v0, s1, 0xE9C
    addiu v0, s1, 0xEAC
    beqz v0, L001D0808
    nop
    lw s2, 0xEAC(s1)
    beqz s2, L001D0808
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0808
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0808
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0808:
    addiu v0, s1, 0xE9C
L001D080C:
    beql v0, zero, L001D0870
    addiu v0, s1, 0xE28
    addiu v0, s1, 0xEA0
    beqz v0, L001D086C
    nop
    lw s2, 0xEA0(s1)
    beqz s2, L001D086C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D086C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D086C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D086C:
    addiu v0, s1, 0xE28
L001D0870:
    beql v0, zero, L001D08D4
    addiu v0, s1, 0xE20
    addiu v0, s1, 0xE2C
    beqz v0, L001D08D0
    nop
    lw s2, 0xE2C(s1)
    beqz s2, L001D08D0
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D08D0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D08D0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D08D0:
    addiu v0, s1, 0xE20
L001D08D4:
    beql v0, zero, L001D0938
    addiu v0, s1, 0xE18
    addiu v0, s1, 0xE24
    beqz v0, L001D0934
    nop
    lw s2, 0xE24(s1)
    beqz s2, L001D0934
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0934
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0934
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0934:
    addiu v0, s1, 0xE18
L001D0938:
    beql v0, zero, L001D099C
    addiu v0, s1, 0xDC8
    addiu v0, s1, 0xE1C
    beqz v0, L001D0998
    nop
    lw s2, 0xE1C(s1)
    beqz s2, L001D0998
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0998
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0998
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0998:
    addiu v0, s1, 0xDC8
L001D099C:
    beql v0, zero, L001D0A00
    addiu v0, s1, 0xDC0
    addiu v0, s1, 0xDCC
    beqz v0, L001D09FC
    nop
    lw s2, 0xDCC(s1)
    beqz s2, L001D09FC
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D09FC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D09FC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D09FC:
    addiu v0, s1, 0xDC0
L001D0A00:
    beql v0, zero, L001D0A64
    addiu v0, s1, 0xDB8
    addiu v0, s1, 0xDC4
    beqz v0, L001D0A60
    nop
    lw s2, 0xDC4(s1)
    beqz s2, L001D0A60
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0A60
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0A60
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0A60:
    addiu v0, s1, 0xDB8
L001D0A64:
    beql v0, zero, L001D0AC8
    addiu v0, s1, 0xDB0
    addiu v0, s1, 0xDBC
    beqz v0, L001D0AC4
    nop
    lw s2, 0xDBC(s1)
    beqz s2, L001D0AC4
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0AC4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0AC4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0AC4:
    addiu v0, s1, 0xDB0
L001D0AC8:
    beql v0, zero, L001D0B2C
    addiu v0, s1, 0xDA8
    addiu v0, s1, 0xDB4
    beqz v0, L001D0B28
    nop
    lw s2, 0xDB4(s1)
    beqz s2, L001D0B28
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0B28
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0B28
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0B28:
    addiu v0, s1, 0xDA8
L001D0B2C:
    beql v0, zero, L001D0B90
    addiu v0, s1, 0xDA0
    addiu v0, s1, 0xDAC
    beqz v0, L001D0B8C
    nop
    lw s2, 0xDAC(s1)
    beqz s2, L001D0B8C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0B8C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0B8C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0B8C:
    addiu v0, s1, 0xDA0
L001D0B90:
    beql v0, zero, L001D0BF4
    addiu v0, s1, 0xD98
    addiu v0, s1, 0xDA4
    beqz v0, L001D0BF0
    nop
    lw s2, 0xDA4(s1)
    beqz s2, L001D0BF0
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0BF0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0BF0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0BF0:
    addiu v0, s1, 0xD98
L001D0BF4:
    beql v0, zero, L001D0C58
    addiu v0, s1, 0xD90
    addiu v0, s1, 0xD9C
    beqz v0, L001D0C54
    nop
    lw s2, 0xD9C(s1)
    beqz s2, L001D0C54
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0C54
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0C54
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0C54:
    addiu v0, s1, 0xD90
L001D0C58:
    beql v0, zero, L001D0CBC
    addiu v0, s1, 0xD88
    addiu v0, s1, 0xD94
    beqz v0, L001D0CB8
    nop
    lw s2, 0xD94(s1)
    beqz s2, L001D0CB8
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0CB8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0CB8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0CB8:
    addiu v0, s1, 0xD88
L001D0CBC:
    beql v0, zero, L001D0D20
    daddu a0, s1, zero
    addiu v0, s1, 0xD8C
    beqz v0, L001D0D1C
    nop
    lw s2, 0xD8C(s1)
    beqz s2, L001D0D1C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0D1C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D0D1C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D0D1C:
    daddu a0, s1, zero
L001D0D20:
    jal CPlayerSpeedContext_Destruct
    daddu a1, zero, zero
    dsll32 v0, s0, 16
    dsra32 v0, v0, 16
    blezl v0, L001D0D44
    daddu v0, s1, zero
    jal func_000D6BF0
    daddu a0, s1, zero
L001D0D40:
    daddu v0, s1, zero
L001D0D44:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on
/* CSonicContext_Destruct was func_001D0340 (address 0x001D0340); evidence: analysis/naming/names.csv */
