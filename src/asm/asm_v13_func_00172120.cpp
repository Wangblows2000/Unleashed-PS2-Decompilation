/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE50(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016DF10(void);
extern "C" void func_0016E480(void);
extern "C" void func_0016E4B0(void);
extern "C" void func_0016E550(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00170EC0(void);
extern "C" void func_001711F0(void);
extern "C" void func_00171E90(void);
extern "C" void func_00182E50(void);
extern "C" void func_00182E60(void);
extern "C" void func_00182E80(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_00183430(void);
extern "C" void func_00183470(void);
extern "C" void func_001834B0(void);
extern "C" void func_001835B0(void);
extern "C" void func_001835D0(void);
extern "C" void func_001835F0(void);
extern "C" void func_00183630(void);
extern "C" void func_00183720(void);
extern "C" void func_00183780(void);
extern "C" void func_001837D0(void);
extern "C" void func_00183860(void);
extern "C" void func_00183CF0(void);
extern "C" void func_00184920(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_00188860(void);
extern "C" void func_00188910(void);
extern "C" void func_00188F90(void);
extern "C" void func_00189010(void);
extern "C" void func_0018A7F0(void);
extern "C" void func_0018AE20(void);
extern "C" void func_0018B630(void);
extern "C" void func_0018B8D0(void);
extern "C" void func_0018BB90(void);
extern "C" void func_0018CBD0(void);
extern "C" void func_0018D040(void);
extern "C" void func_0018D640(void);
extern "C" void func_0018D6F0(void);
extern "C" void func_0018EAC0(void);
extern "C" void func_0018F380(void);
extern "C" void func_0018F5B0(void);
extern "C" void func_0018F820(void);
extern "C" void func_0018FD90(void);
extern "C" void func_00190440(void);
extern "C" void func_001904B0(void);
extern "C" void func_00190510(void);
extern "C" void func_00191B60(void);
extern "C" void func_00192100(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA620(void);
extern "C" void func_001FE690(void);
extern "C" void func_001FE9D0(void);
extern "C" void func_001FEE70(void);
extern "C" void func_0020F470(void);
extern "C" void func_00211690(void);
extern "C" void func_002119A0(void);
extern "C" void func_002119F0(void);
extern "C" void func_00211A00(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_00212E90(void);
extern "C" void func_002131B0(void);
extern "C" void func_002131C0(void);
extern "C" void func_00213240(void);
extern "C" void func_00213680(void);
#pragma schedule off
extern "C" asm void func_00172120(void) {
    addiu sp, sp, -0x780
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    daddu s0, a1, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    jal func_00164070
    mov.s $f20, $f12
    daddu s1, v0, zero
    daddu a1, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x760
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x76C(sp)
    addiu a0, sp, 0x4D0
    jal func_00189010
    daddu a1, s1, zero
    addiu a0, sp, 0x750
    jal func_0016FF70
    addiu a1, sp, 0x4D0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    daddu a0, s1, zero
    sw v1, 0x4DC(sp)
    sw v1, 0x74C(sp)
    sw v0, 0x744(sp)
    sw zero, 0x740(sp)
    jal func_00182E60
    sw zero, 0x748(sp)
    andi s2, v0, 0xFF
    jal func_00182E50
    daddu a0, s1, zero
    andi s0, v0, 0xFF
    addiu a0, sp, 0x730
    jal func_001835D0
    daddu a1, s1, zero
    addiu a0, sp, 0x720
    jal func_0016DE60
    daddu a1, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x710
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x720
    jal func_001F9760
    sw v0, 0x71C(sp)
    addiu a0, sp, 0x700
    jal func_0016DF10
    daddu a1, s1, zero
    jal func_0016E550
    daddu a0, s1, zero
    daddu s3, v0, zero
    addiu a0, sp, 0x6F0
    jal func_00183250
    daddu a1, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x6E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x6F0
    jal func_001F9760
    sw v0, 0x6EC(sp)
    addiu a0, sp, 0x6D0
    jal func_001835B0
    daddu a1, s1, zero
    daddu a0, s1, zero
    jal func_001834B0
    addiu a1, sp, 0x710
    daddu a0, s1, zero
    jal func_00183470
    addiu a1, sp, 0x6E0
    beql s0, zero, L001722A4
    daddu a0, s1, zero
    addiu a0, sp, 0x4C0
    jal func_001835B0
    daddu a1, s1, zero
    jal func_0018B630
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x4B0
    jal func_0016F6D0
    addiu a1, sp, 0x4C0
    addiu a0, sp, 0x720
    jal func_001F92E0
    addiu a1, sp, 0x4B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4BC(sp)
    sw v0, 0x4CC(sp)
    daddu a0, s1, zero
L001722A4:
    jal func_0016E480
    nop
    beql v0, zero, L001723C4
    daddu a0, s1, zero
    addiu a0, sp, 0x6C0
    jal func_0016E4B0
    daddu a1, s1, zero
    lwc1 $f0, 0x6C8(sp)
    addiu a0, sp, 0x470
    addiu a1, sp, 0x700
    neg.s $f0, $f0
    jal func_001FA1B0
    swc1 $f0, 0x6C8(sp)
    addiu a0, sp, 0x460
    addiu a1, sp, 0x470
    jal func_001FA620
    addiu a2, sp, 0x6C0
    addiu a0, sp, 0x450
    addiu a1, sp, 0x6C0
    jal func_000DB420
    addiu a2, sp, 0x460
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x730
    sw v0, 0x45C(sp)
    jal func_00212E30
    sw v0, 0x46C(sp)
    daddu a0, s3, zero
    jal func_00212DD0
    addiu a1, sp, 0x720
    daddu a0, s3, zero
    jal func_002119A0
    addiu a1, sp, 0x6C0
    addiu a0, sp, 0x440
    jal func_0016DF10
    daddu a1, s1, zero
    daddu a0, s3, zero
    jal func_00211690
    addiu a1, sp, 0x440
    jal func_00188F90
    daddu a0, s1, zero
    daddu a1, v0, zero
    jal func_002131B0
    daddu a0, s3, zero
    jal func_0018A7F0
    daddu a0, s1, zero
    mov.s $f12, $f0
    jal func_002131C0
    daddu a0, s3, zero
    lwc1 $f12, -0x7E64(gp)
    jal func_00213240
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_00213680
    addiu a1, sp, 0x6C0
    daddu a0, s3, zero
    jal func_0020F470
    mov.s $f12, $f20
    addiu a0, sp, 0x430
    jal func_00212E20
    daddu a1, s3, zero
    addiu a0, sp, 0x420
    addiu a1, sp, 0x720
    jal func_000DB420
    addiu a2, sp, 0x430
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x42C(sp)
    sw v0, 0x43C(sp)
    sw v0, 0x6CC(sp)
    daddu a0, s1, zero
L001723C4:
    jal func_001856C0
    addiu a1, zero, 0x48
    beqz v0, L001723F4
    nop
    lui a2, 0x7C
    addiu a0, sp, 0x410
    addiu a1, sp, 0x760
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x41C(sp)
L001723F4:
    beql s2, zero, L00172464
    daddu a0, s3, zero
    addiu a0, sp, 0x400
    jal func_001835B0
    daddu a1, s1, zero
    addiu a0, sp, 0x3F0
    jal func_001835B0
    daddu a1, s1, zero
    addiu a0, sp, 0x760
    jal func_001F9300
    addiu a1, sp, 0x400
    mtc1 zero, $f12
    nop
    c.lt.s $f12, $f0
    bc1fl L00172434
    mov.s $f12, $f0
L00172434:
    addiu a0, sp, 0x3E0
    jal func_0016F6E0
    addiu a1, sp, 0x3F0
    addiu a0, sp, 0x760
    jal func_001F92F0
    addiu a1, sp, 0x3E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x3EC(sp)
    sw v0, 0x3FC(sp)
    sw v0, 0x40C(sp)
    daddu a0, s3, zero
L00172464:
    jal func_00212E30
    addiu a1, sp, 0x730
    daddu a0, s3, zero
    jal func_00212DD0
    addiu a1, sp, 0x720
    daddu a0, s3, zero
    jal func_002119A0
    addiu a1, sp, 0x760
    addiu a0, sp, 0x3D0
    jal func_0016DF10
    daddu a1, s1, zero
    daddu a0, s3, zero
    jal func_00211690
    addiu a1, sp, 0x3D0
    jal func_00188F90
    daddu a0, s1, zero
    daddu a1, v0, zero
    jal func_002131B0
    daddu a0, s3, zero
    jal func_0018A7F0
    daddu a0, s1, zero
    mov.s $f12, $f0
    jal func_002131C0
    daddu a0, s3, zero
    lwc1 $f12, -0x7E64(gp)
    jal func_00213240
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_00213680
    addiu a1, sp, 0x760
    daddu a0, s3, zero
    jal func_0020F470
    mov.s $f12, $f20
    addiu a0, sp, 0x3C0
    jal func_002119F0
    daddu a1, s3, zero
    addiu a0, sp, 0x3B0
    addiu a1, sp, 0x6F0
    jal func_000DB420
    addiu a2, sp, 0x3C0
    lui v0, 0x85
    addiu a0, sp, 0x3A0
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x3BC(sp)
    jal func_00212E20
    sw v0, 0x3CC(sp)
    addiu a0, sp, 0x390
    addiu a1, sp, 0x720
    jal func_000DB420
    addiu a2, sp, 0x3A0
    lui v0, 0x85
    addiu a0, sp, 0x6F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x730
    sw v0, 0x39C(sp)
    jal func_001F9300
    sw v0, 0x3AC(sp)
    mov.s $f22, $f0
    addiu a0, sp, 0x6E0
    jal func_001F9300
    addiu a1, sp, 0x730
    c.le.s $f22, $f0
    bc1t L00172600
    mov.s $f21, $f0
    lw a0, 0x114(s1)
    addiu a1, sp, 0x778
    addiu a2, sp, 0x774
    jal func_00167510
    addiu a3, zero, 0x3
    beql v0, zero, L00172594
    lwc1 $f0, -0x5154(gp)
    jal func_00167660
    lw a0, 0x778(sp)
    lwc1 $f1, 0x774(sp)
    mul.s $f0, $f1, $f0
L00172594:
    c.lt.s $f22, $f0
    bc1f L001725A4
    nop
    mov.s $f0, $f22
L001725A4:
    c.le.s $f21, $f0
    bc1tl L001725B0
    mov.s $f21, $f0
L001725B0:
    mov.s $f12, $f21
    addiu a0, sp, 0x380
    jal func_0016F6D0
    addiu a1, sp, 0x730
    mov.s $f12, $f22
    addiu a0, sp, 0x370
    jal func_0016F6D0
    addiu a1, sp, 0x730
    addiu a0, sp, 0x360
    addiu a1, sp, 0x380
    jal func_000ED2F0
    addiu a2, sp, 0x370
    addiu a0, sp, 0x6F0
    jal func_001F92E0
    addiu a1, sp, 0x360
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x36C(sp)
    sw v0, 0x37C(sp)
    sw v0, 0x38C(sp)
L00172600:
    jal func_00184920
    daddu a0, s1, zero
    beqz v0, L0017285C
    nop
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x34
    beqz v0, L0017285C
    nop
    lui v0, 0x85
    addiu a0, sp, 0x690
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x69C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x6A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x6AC(sp)
    addiu a0, sp, 0x680
    jal func_001835D0
    daddu a1, s1, zero
    addiu a0, sp, 0x670
    jal func_0016FF70
    addiu a1, sp, 0x680
    lwc1 $f12, -0x7EFC(gp)
    addiu a0, sp, 0x350
    jal func_0016F6D0
    addiu a1, sp, 0x680
    addiu a0, sp, 0x660
    addiu a1, sp, 0x720
    jal func_000ED300
    addiu a2, sp, 0x350
    lui v0, 0x85
    addiu a0, sp, 0x6F0
    addiu v0, v0, -0x5D40
    jal func_001F93A0
    sw v0, 0x35C(sp)
    lui v0, 0x4080
    addiu a0, sp, 0x340
    mtc1 v0, $f1
    addiu a1, sp, 0x670
    add.s $f1, $f1, $f0
    lwc1 $f0, -0x7EFC(gp)
    jal func_0016F6D0
    add.s $f12, $f0, $f1
    addiu a0, sp, 0x650
    addiu a1, sp, 0x660
    jal func_000ED300
    addiu a2, sp, 0x340
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    jal func_001FE690
    sw v0, 0x34C(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x320
    addiu a1, zero, 0x15
    jal func_001FE9D0
    addiu a2, zero, 0x17
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu a0, s1, zero
    addiu a1, sp, 0x690
    addiu a2, sp, 0x660
    addiu a3, sp, 0x650
    jal func_00182E80
    daddu t0, v0, zero
    beqz v0, L00172838
    nop
    lui v0, 0x3F80
    lui v1, 0x85
    sw v0, 0x624(sp)
    addiu v1, v1, -0x5D40
    addiu v0, zero, 0x1
    sw v1, 0x62C(sp)
    sw v1, 0x63C(sp)
    addiu a0, sp, 0x310
    sb v0, 0x610(sp)
    addiu a1, sp, 0x620
    addiu a2, sp, 0x690
    sw zero, 0x620(sp)
    sw zero, 0x628(sp)
    sw zero, 0x630(sp)
    sw zero, 0x634(sp)
    jal func_000DB420
    sw zero, 0x638(sp)
    lui v0, 0x85
    lui a2, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x300
    sw v0, 0x31C(sp)
    addiu a1, sp, 0x630
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    addiu a0, sp, 0x2F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x720
    sw v0, 0x30C(sp)
    jal func_000ED2F0
    addiu a2, sp, 0x6A0
    jal func_001F93A0
    addiu a0, sp, 0x2F0
    lwc1 $f1, -0x7EE4(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x600
    sw v0, 0x2FC(sp)
    addiu a1, sp, 0x690
    jal func_001F93C0
    sub.s $f21, $f0, $f1
    addiu a0, sp, 0x2E0
    jal func_0016FF70
    addiu a1, sp, 0x600
    mov.s $f12, $f21
    addiu a0, sp, 0x2D0
    jal func_0016F6D0
    addiu a1, sp, 0x2E0
    addiu a0, sp, 0x2C0
    addiu a1, sp, 0x600
    jal func_000DB420
    addiu a2, sp, 0x2D0
    lui v0, 0x85
    addiu a0, sp, 0x720
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x600
    sw v0, 0x2CC(sp)
    sw v0, 0x2DC(sp)
    jal func_001F92E0
    sw v0, 0x2EC(sp)
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x610
    jal func_001837D0
    sw v0, 0x60C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x63C(sp)
    sw v0, 0x62C(sp)
L00172838:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x65C(sp)
    sw v0, 0x66C(sp)
    sw v0, 0x67C(sp)
    sw v0, 0x68C(sp)
    sw v0, 0x6AC(sp)
    b L00172FF0
    sw v0, 0x69C(sp)
L0017285C:
    beql s0, zero, L00172B24
    daddu a0, s4, zero
    addiu a0, sp, 0x2B0
    jal func_001835B0
    daddu a1, s1, zero
    daddu a0, s1, zero
    addiu a1, sp, 0x720
    addiu a2, sp, 0x2B0
    jal func_00183860
    mov.s $f12, $f20
    andi s5, v0, 0xFF
    daddu a0, s1, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_0018FD90
    sw v0, 0x2BC(sp)
    beql v0, zero, L001728AC
    daddu a0, s1, zero
    b L001728D0
    daddiu s2, zero, 0x1
L001728AC:
    jal func_0018AE20
    nop
    lui v0, 0xBF00
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L001728D0
    daddiu s2, zero, 0x1
    daddu s2, zero, zero
L001728D0:
    lui v0, 0x85
    addiu a0, sp, 0x5F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x5E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5EC(sp)
    jal func_00164070
    daddu a0, s4, zero
    daddu s0, v0, zero
    jal func_0018FD90
    daddu a0, s0, zero
    bnez v0, L0017295C
    nop
    daddu a0, s0, zero
    addiu a1, sp, 0x77C
    addiu a2, sp, 0x5F0
    addiu a3, sp, 0x5E0
    jal func_0018F820
    addiu t0, sp, 0x720
    beqz v0, L0017295C
    nop
    lwc1 $f1, 0x77C(sp)
    lwc1 $f0, -0x7D2C(gp)
    c.le.s $f1, $f0
    bc1t L0017295C
    nop
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    addiu a2, sp, 0x5F0
    jal func_0018B8D0
    addiu a3, sp, 0x5E0
L0017295C:
    beql s5, zero, L00172A1C
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_00182E60
    daddu s0, zero, zero
    beqz v0, L001729A4
    nop
    addiu a0, sp, 0x2A0
    jal func_001835B0
    daddu a1, s1, zero
    daddu a0, s1, zero
    addiu a1, sp, 0x750
    jal func_0018D640
    addiu a2, sp, 0x2A0
    lui v0, 0x85
    daddiu s0, zero, 0x1
    addiu v0, v0, -0x5D40
    sw v0, 0x2AC(sp)
L001729A4:
    bnez s0, L00172B10
    nop
    beql s2, zero, L00172A0C
    daddu a0, s1, zero
    addiu a0, sp, 0x290
    addiu a1, sp, 0x720
    jal func_000DB420
    addiu a2, sp, 0x710
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x6F0
    sw v0, 0x29C(sp)
    jal func_000DB420
    addiu a2, sp, 0x6E0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x720
    sw v0, 0x28C(sp)
    addiu a2, sp, 0x6F0
    addiu a3, sp, 0x730
    jal func_0018D6F0
    mov.s $f12, $f20
    b L00172B10
    nop
L00172A0C:
    jal func_00183630
    nop
    b L00172B10
    nop
L00172A1C:
    jal func_0018FD90
    nop
    bnel v0, zero, L00172AC0
    lui v0, 0x85
    beql s2, zero, L00172AB0
    daddu a0, s1, zero
    addiu a0, sp, 0x270
    addiu a1, sp, 0x720
    jal func_000DB420
    addiu a2, sp, 0x710
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x6F0
    sw v0, 0x27C(sp)
    jal func_000DB420
    addiu a2, sp, 0x6E0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x720
    sw v0, 0x26C(sp)
    addiu a2, sp, 0x6F0
    addiu a3, sp, 0x730
    jal func_0018D6F0
    mov.s $f12, $f20
    jal func_00182E60
    daddu a0, s1, zero
    beqz v0, L00172B10
    nop
    daddu a0, s1, zero
    addiu a1, sp, 0x720
    addiu a2, sp, 0x730
    jal func_0018CBD0
    mov.s $f12, $f20
    b L00172B10
    nop
L00172AB0:
    jal func_00183630
    nop
    b L00172B10
    nop
L00172AC0:
    addiu a0, sp, 0x5D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x5C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5CC(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0x5D0
    jal func_0018BB90
    addiu a2, sp, 0x5C0
    daddu a0, s1, zero
    jal func_00183780
    addiu a1, sp, 0x5C0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5CC(sp)
    sw v0, 0x5DC(sp)
L00172B10:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5EC(sp)
    b L00172FF0
    sw v0, 0x5FC(sp)
L00172B24:
    addiu a1, sp, 0x720
    jal func_00171E90
    addiu a2, sp, 0x710
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x594(sp)
    sw v1, 0x59C(sp)
    daddu a0, s1, zero
    sw v1, 0x5AC(sp)
    addiu a1, zero, 0xF
    sb zero, 0x580(sp)
    daddu s0, zero, zero
    sw zero, 0x590(sp)
    sw zero, 0x598(sp)
    sw zero, 0x5A0(sp)
    sw zero, 0x5A4(sp)
    jal func_001856C0
    sw zero, 0x5A8(sp)
    beql v0, zero, L00172C80
    addiu a0, sp, 0x1E0
    addiu a0, sp, 0x250
    jal func_001F93C0
    addiu a1, sp, 0x6E0
    daddu a0, s3, zero
    addiu a1, sp, 0x580
    mov.s $f12, $f20
    addiu a2, sp, 0x250
    jal func_00211A00
    addiu a3, zero, 0x1
    lbu v0, 0x580(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    beqz v0, L00172E00
    sw v1, 0x25C(sp)
    daddu a0, s1, zero
    jal func_00188860
    addiu a1, sp, 0x590
    daddu a0, s1, zero
    jal func_001856E0
    addiu a1, zero, 0x1
    daddu a0, s1, zero
    jal func_001856E0
    addiu a1, zero, 0x2
    addiu a0, sp, 0x240
    jal func_00212E90
    daddu a1, s3, zero
    lwc1 $f12, -0x7EE4(gp)
    addiu a0, sp, 0x230
    jal func_0016F6D0
    addiu a1, sp, 0x590
    addiu a0, sp, 0x220
    addiu a1, sp, 0x240
    jal func_000ED300
    addiu a2, sp, 0x230
    addiu a0, sp, 0x210
    addiu a1, sp, 0x720
    jal func_000DB420
    addiu a2, sp, 0x220
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x730
    sw v0, 0x21C(sp)
    addiu a2, sp, 0x590
    sw v0, 0x22C(sp)
    sw v0, 0x23C(sp)
    jal func_000DB420
    sw v0, 0x24C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x20C(sp)
    jal func_00183430
    daddiu s0, zero, 0x1
    daddu a0, s1, zero
    jal func_0018F380
    addiu a1, sp, 0x1F0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x29
    jal func_001856D0
    sw v0, 0x1FC(sp)
    b L00172E04
    lbu v0, 0x580(sp)
L00172C80:
    jal func_0016FF70
    addiu a1, sp, 0x730
    daddu a0, s3, zero
    addiu a1, sp, 0x580
    mov.s $f12, $f20
    addiu a2, sp, 0x1E0
    jal func_00211A00
    addiu a3, zero, 0x1
    lbu v0, 0x580(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    beqz v0, L00172E00
    sw v1, 0x1EC(sp)
    addiu a0, sp, 0x570
    jal func_00212E90
    daddu a1, s3, zero
    lwc1 $f12, -0x7EC0(gp)
    addiu a0, sp, 0x1D0
    jal func_0016F6D0
    addiu a1, sp, 0x590
    addiu a0, sp, 0x560
    addiu a1, sp, 0x570
    jal func_000ED300
    addiu a2, sp, 0x1D0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x1C0
    sw v1, 0x1DC(sp)
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x590
    addiu a0, sp, 0x550
    addiu a1, sp, 0x570
    jal func_000ED2F0
    addiu a2, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x520
    addiu v0, v0, -0x5D40
    sw v0, 0x1CC(sp)
    jal func_001F94C0
    sw v0, 0x52C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x530
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x53C(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0x520
    addiu a2, sp, 0x560
    jal func_00190510
    addiu a3, sp, 0x550
    beql v0, zero, L00172DA8
    daddu a0, s1, zero
    lw a1, 0x540(sp)
    jal func_001904B0
    daddu a0, s1, zero
    beql v0, zero, L00172D74
    lw a1, 0x540(sp)
    sb zero, 0x580(sp)
    lw a1, 0x540(sp)
L00172D74:
    jal func_0018F5B0
    daddu a0, s1, zero
    bnel v0, zero, L00172D8C
    daddu a0, s1, zero
    sb zero, 0x580(sp)
    daddu a0, s1, zero
L00172D8C:
    addiu a1, sp, 0x750
    jal func_0018D640
    addiu a2, sp, 0x590
    bnel v0, zero, L00172DC4
    lbu v0, 0x580(sp)
    b L00172DC0
    sb zero, 0x580(sp)
L00172DA8:
    addiu a1, sp, 0x750
    jal func_0018D640
    addiu a2, sp, 0x590
    bnez v0, L00172DC0
    nop
    sb zero, 0x580(sp)
L00172DC0:
    lbu v0, 0x580(sp)
L00172DC4:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x53C(sp)
    sw v1, 0x52C(sp)
    sw v1, 0x55C(sp)
    sw v1, 0x56C(sp)
    beqz v0, L00172E00
    sw v1, 0x57C(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0x720
    jal func_0018D040
    mov.s $f12, $f20
    bnez v0, L00172E00
    nop
    sb zero, 0x580(sp)
L00172E00:
    lbu v0, 0x580(sp)
L00172E04:
    bnel v0, zero, L00172E88
    lbu v0, 0x580(sp)
    lwc1 $f1, 0x734(sp)
    lwc1 $f0, -0x7DA4(gp)
    c.lt.s $f1, $f0
    bc1f L00172E84
    nop
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x580
    sw v0, 0x1BC(sp)
    mov.s $f12, $f20
    lui v0, 0xBF80
    addiu a2, sp, 0x1B0
    sw v0, 0x1B4(sp)
    addiu a3, zero, 0x1
    sw zero, 0x1B0(sp)
    jal func_00211A00
    sw zero, 0x1B8(sp)
    lbu v0, 0x580(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    beqz v0, L00172E84
    sw v1, 0x1BC(sp)
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x730
    jal func_000DB420
    addiu a2, sp, 0x590
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
L00172E84:
    lbu v0, 0x580(sp)
L00172E88:
    beqz v0, L00172FE0
    nop
    addiu a0, sp, 0x590
    jal func_001F9300
    addiu a1, sp, 0x6F0
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1f L00172FE0
    nop
    beql s0, zero, L00172ED0
    addiu a0, sp, 0x190
    daddu a0, s1, zero
    jal func_001837D0
    addiu a1, sp, 0x580
    b L00172FE0
    nop
L00172ED0:
    jal func_00212E90
    daddu a1, s3, zero
    lwc1 $f12, -0x7EE4(gp)
    addiu a0, sp, 0x180
    jal func_0016F6D0
    addiu a1, sp, 0x590
    addiu a0, sp, 0x510
    addiu a1, sp, 0x190
    jal func_000ED300
    addiu a2, sp, 0x180
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x510
    sw v0, 0x18C(sp)
    addiu a2, sp, 0x590
    sw v0, 0x19C(sp)
    jal func_0018CBD0
    mov.s $f12, $f20
    addiu a0, sp, 0x170
    jal func_001835B0
    daddu a1, s1, zero
    addiu a0, sp, 0x170
    jal func_001F9300
    addiu a1, sp, 0x6F0
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.le.s $f0, $f1
    bc1f L00172F50
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L00172F50:
    lui v0, 0x85
    andi v1, v1, 0xFF
    addiu v0, v0, -0x5D40
    beqz v1, L00172F6C
    sw v0, 0x17C(sp)
    jal func_00183630
    daddu a0, s1, zero
L00172F6C:
    addiu a0, sp, 0x160
    jal func_001835B0
    daddu a1, s1, zero
    daddu a0, s1, zero
    addiu a1, sp, 0x750
    jal func_0018D640
    addiu a2, sp, 0x160
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L00172FCC
    sw v0, 0x16C(sp)
    daddu a0, s1, zero
    jal func_001837D0
    addiu a1, sp, 0x580
    daddu a0, s1, zero
    jal func_00191B60
    addiu a1, sp, 0x6F0
    beqz v0, L00172FD4
    nop
    jal func_00183630
    daddu a0, s1, zero
    b L00172FD4
    nop
L00172FCC:
    jal func_00183630
    daddu a0, s1, zero
L00172FD4:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x51C(sp)
L00172FE0:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5AC(sp)
    sw v0, 0x59C(sp)
L00172FF0:
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0xA
    beql v0, zero, L00173010
    daddu a0, s1, zero
    jal func_00183630
    daddu a0, s1, zero
    daddu a0, s1, zero
L00173010:
    jal func_00182E60
    nop
    beql v0, zero, L001730B0
    addiu a0, sp, 0x100
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x2F
    beql v0, zero, L00173074
    addiu a0, sp, 0x120
    addiu a0, sp, 0x150
    jal func_001835B0
    daddu a1, s1, zero
    addiu a0, sp, 0x140
    jal func_0016FF70
    addiu a1, sp, 0x150
    addiu a0, sp, 0x130
    addiu a1, sp, 0x730
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    b L0017309C
    sw v0, 0x15C(sp)
L00173074:
    jal func_001835B0
    daddu a1, s1, zero
    addiu a0, sp, 0x110
    addiu a1, sp, 0x730
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
L0017309C:
    daddu a0, s1, zero
    jal func_00183CF0
    mov.s $f12, $f20
    b L001730DC
    daddu a0, s1, zero
L001730B0:
    jal func_001835D0
    daddu a1, s1, zero
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x730
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    daddu a0, s1, zero
L001730DC:
    jal func_001832D0
    addiu a1, sp, 0x6F0
    daddu a0, s1, zero
    jal func_001835F0
    addiu a1, sp, 0x730
    jal func_00182E60
    daddu a0, s1, zero
    beql v0, zero, L0017326C
    daddu a0, s1, zero
    addiu a0, sp, 0x500
    jal func_00188910
    daddu a1, s1, zero
    addiu a0, sp, 0xE0
    jal func_00190440
    daddu a1, s1, zero
    addiu a0, sp, 0x500
    jal func_001F92E0
    addiu a1, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    jal func_00183720
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xC0
    daddu a1, s1, zero
    jal func_00192100
    addiu a2, sp, 0xD0
    addiu a0, sp, 0x500
    jal func_001F92E0
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0x730
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x500
    sw v0, 0xCC(sp)
    jal func_001F9300
    sw v0, 0xDC(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x4F0
    jal func_0016F6E0
    addiu a1, sp, 0x730
    addiu a0, sp, 0x4E0
    addiu a1, sp, 0x500
    jal func_000ED2F0
    addiu a2, sp, 0x4F0
    jal func_001F93B0
    addiu a0, sp, 0x4E0
    lwc1 $f1, -0x7EE4(gp)
    c.le.s $f0, $f1
    bc1tl L00173218
    addiu a0, sp, 0x730
    daddu a0, s3, zero
    jal func_00212E30
    addiu a1, sp, 0x730
    daddu a0, s3, zero
    jal func_00212DD0
    addiu a1, sp, 0x720
    daddu a0, s3, zero
    jal func_00211690
    addiu a1, sp, 0x700
    daddu a0, s3, zero
    jal func_002119A0
    addiu a1, sp, 0x4E0
    daddu a0, s3, zero
    jal func_0020F470
    mov.s $f12, $f20
    daddu a1, s3, zero
    jal func_00212E20
    addiu a0, sp, 0xB0
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x720
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    addiu a0, sp, 0x730
L00173218:
    jal func_001F9300
    addiu a1, sp, 0x4F0
    mov.s $f12, $f0
    addiu a0, sp, 0x90
    jal func_0016F6E0
    addiu a1, sp, 0x730
    addiu a0, sp, 0x80
    addiu a1, sp, 0x90
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x720
    jal func_001F92E0
    addiu a1, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0x4EC(sp)
    sw v0, 0x4FC(sp)
    sw v0, 0x50C(sp)
    daddu a0, s1, zero
L0017326C:
    jal func_001856C0
    addiu a1, zero, 0xF
    bnel v0, zero, L001732B8
    daddu a0, s1, zero
    daddu a0, s4, zero
    addiu a1, sp, 0x720
    addiu a2, sp, 0x6F0
    addiu a3, sp, 0x6E0
    jal func_00170EC0
    addiu t0, sp, 0x730
    andi v0, v0, 0xFF
    bnez v0, L001732B4
    nop
    daddu a0, s4, zero
    addiu a1, sp, 0x730
    mov.s $f12, $f20
    jal func_001711F0
    addiu a2, sp, 0x6E0
L001732B4:
    daddu a0, s1, zero
L001732B8:
    jal func_001832D0
    addiu a1, sp, 0x6F0
    daddu a0, s1, zero
    jal func_0016DE50
    addiu a1, sp, 0x720
    daddu a0, s1, zero
    jal func_001835F0
    addiu a1, sp, 0x730
    daddu a0, s1, zero
    jal func_0018EAC0
    addiu a1, sp, 0x6F0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x6DC(sp)
    sw v1, 0x6EC(sp)
    sw v1, 0x6FC(sp)
    sw v1, 0x71C(sp)
    sw v1, 0x72C(sp)
    sw v1, 0x73C(sp)
    sw v1, 0x75C(sp)
    sw v1, 0x76C(sp)
    ld ra, 0x70(sp)
    lwc1 $f22, 0x8(sp)
    lq s5, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    sw v1, 0x74C(sp)
    jr ra
    addiu sp, sp, 0x780
}
#pragma schedule on

