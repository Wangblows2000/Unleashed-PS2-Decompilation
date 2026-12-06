/* ASM FALLBACK: 4 C attempts did not reproduce the original (loop iterator register allocation) */
#include "common.h"
extern "C" void func_000FEA60(void);
extern "C" void func_00109B10(void);
extern "C" void func_0021FDE0(void);
extern "C" void func_002211F0(void);
extern "C" void func_00221560(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void CSDLIB_CSceneObserver_Construct(void);
extern "C" void func_0028DEE0(void);
extern "C" void func_0028DF20(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void CSDLIB_CResourceBase_CSDLIB_Scene_Construct2(void) {
    addiu sp, sp, -0x80
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    beqz s3, L00286A14
    sq s0, 0x0(sp)
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x1FB0
    addiu v0, v0, 0x1FC0
    sw v1, 0x0(s3)
    sw v0, 0x10(s3)
    lw t9, 0x0(a0)
    lw t9, 0x28(t9)
    jalr ra, t9
    nop
    daddu s1, v0, zero
    lui v0, 0x76
    ld v1, -0x1D40(v0)
    lui v0, 0x76
    sd v1, 0x60(sp)
    lwc1 $f0, -0x1D38(v0)
    swc1 $f0, 0x68(sp)
    lw s4, 0x1C(s3)
    b L00286738
    addiu s0, s3, 0x18
L00286718:
    daddu a1, s1, zero
    dsra32 v0, v0, 0
    lw a0, 0x8(v0)
    jal func_0053A030
    addiu t9, sp, 0x60
    dsll32 v0, s4, 0
    dsra32 v0, v0, 0
    lw s4, 0x4(v0)
L00286738:
    dsll32 v0, s4, 0
    dsra32 v0, v0, 0
    bnel v0, s0, L00286718
    dsll32 v0, s4, 0
    addiu v0, s3, 0x18
    addiu a0, sp, 0x74
    sw v0, 0x6C(sp)
    addiu a1, s3, 0x14
    lw v0, 0x1C(s3)
    addiu a2, sp, 0x70
    addiu a3, sp, 0x6C
    jal func_00109B10
    sw v0, 0x70(sp)
    lw v0, 0xE0(s3)
    b L0028678C
    sw v0, 0x7C(sp)
L00286778:
    jal func_000FEA60
    addiu a0, sp, 0x7C
    jal func_002864C0
    addiu a0, s0, 0x14
    sw zero, 0x40(v0)
L0028678C:
    lw s0, 0x7C(sp)
    addiu v0, s3, 0xD8
    bne s0, v0, L00286778
    nop
    lw a0, 0x84(s3)
    beql a0, zero, L002867C0
    lw a0, 0x88(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, -0x1
    sw zero, 0x84(s3)
    lw a0, 0x88(s3)
L002867C0:
    beql a0, zero, L002867E0
    lw a0, 0x8C(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, -0x1
    sw zero, 0x88(s3)
    lw a0, 0x8C(s3)
L002867E0:
    beql a0, zero, L00286800
    lw a0, 0xF4(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, -0x1
    sw zero, 0x8C(s3)
    lw a0, 0xF4(s3)
L00286800:
    jal func_0028DF20
    nop
    lw a0, 0xAC(s3)
    beql a0, zero, L00286834
    addiu a0, s3, 0xE8
    beql a0, zero, L00286830
    sw zero, 0xAC(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
    sw zero, 0xAC(s3)
L00286830:
    addiu a0, s3, 0xE8
L00286834:
    beql a0, zero, L00286854
    addiu a0, s3, 0xD4
    lui v0, 0x85
    daddu a1, zero, zero
    addiu v0, v0, 0x370
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(s3)
    addiu a0, s3, 0xD4
L00286854:
    beql a0, zero, L0028687C
    addiu a0, s3, 0xB4
    beqz a0, L00286878
    nop
    lw a1, 0xD8(s3)
    beqz a1, L00286878
    nop
    jal func_00221560
    nop
L00286878:
    addiu a0, s3, 0xB4
L0028687C:
    beql a0, zero, L0028689C
    addiu a0, s3, 0xA4
    lui v0, 0x85
    daddu a1, zero, zero
    addiu v0, v0, 0x1FE0
    jal CSDLIB_CSceneObserver_Construct
    sw v0, 0xB4(s3)
    addiu a0, s3, 0xA4
L0028689C:
    beql a0, zero, L002868BC
    addiu a0, s3, 0x70
    lui v0, 0x85
    daddu a1, zero, zero
    addiu v0, v0, 0x380
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA4(s3)
    addiu a0, s3, 0x70
L002868BC:
    beql a0, zero, L002868E4
    addiu a0, s3, 0x60
    beqz a0, L002868E0
    nop
    lw a1, 0x74(s3)
    beqz a1, L002868E0
    nop
    jal func_002211F0
    nop
L002868E0:
    addiu a0, s3, 0x60
L002868E4:
    beql a0, zero, L0028690C
    addiu a0, s3, 0x50
    beqz a0, L00286908
    nop
    lw a1, 0x64(s3)
    beqz a1, L00286908
    nop
    jal func_002211F0
    nop
L00286908:
    addiu a0, s3, 0x50
L0028690C:
    beql a0, zero, L00286934
    addiu a0, s3, 0x40
    beqz a0, L00286930
    nop
    lw a1, 0x54(s3)
    beqz a1, L00286930
    nop
    jal func_002211F0
    nop
L00286930:
    addiu a0, s3, 0x40
L00286934:
    beql a0, zero, L0028695C
    addiu a0, s3, 0x30
    beqz a0, L00286958
    nop
    lw a1, 0x44(s3)
    beqz a1, L00286958
    nop
    jal func_002211F0
    nop
L00286958:
    addiu a0, s3, 0x30
L0028695C:
    beql a0, zero, L00286984
    addiu a0, s3, 0x20
    beqz a0, L00286980
    nop
    lw a1, 0x34(s3)
    beqz a1, L00286980
    nop
    jal func_002211F0
    nop
L00286980:
    addiu a0, s3, 0x20
L00286984:
    beql a0, zero, L002869AC
    addiu a0, s3, 0x10
    beqz a0, L002869A8
    nop
    lw a1, 0x24(s3)
    beqz a1, L002869A8
    nop
    jal func_002211F0
    nop
L002869A8:
    addiu a0, s3, 0x10
L002869AC:
    jal func_0021FDE0
    daddu a1, zero, zero
    beql s3, zero, L002869EC
    dsll32 v0, s2, 16
    lui v0, 0x85
    addiu a0, s3, 0x4
    addiu v0, v0, 0x360
    sw v0, 0x0(s3)
    beqz a0, L002869E8
    sw zero, 0xC(s3)
    lui v0, 0x85
    daddu a1, zero, zero
    addiu v0, v0, -0x5ED0
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x4(s3)
L002869E8:
    dsll32 v0, s2, 16
L002869EC:
    dsra32 v0, v0, 16
    blezl v0, L00286A18
    daddu v0, s3, zero
    jal func_0028DEE0
    nop
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    lw t9, 0x18(t9)
    jalr ra, t9
    daddu a1, s3, zero
L00286A14:
    daddu v0, s3, zero
L00286A18:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on
/* CSDLIB_CResourceBase_CSDLIB_Scene_Construct2 was func_002866A0 (address 0x002866A0); evidence: analysis/naming/names.csv */
