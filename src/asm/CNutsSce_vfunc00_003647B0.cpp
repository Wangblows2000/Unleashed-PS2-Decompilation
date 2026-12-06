/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_getinteger_Wrapper3(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5230(void);
extern "C" void func_001F5340(void);
#pragma schedule off
extern "C" asm void CNutsSce_vfunc00(void) {
    addiu sp, sp, -0x340
    lui a2, 0x76
    sd ra, 0x70(sp)
    addiu a2, a2, 0x640
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    addiu a1, sp, 0xC0
    sq s0, 0x0(sp)
    addiu a0, zero, 0x20
    daddu s0, zero, zero
L003647F0:
    lb v1, 0x0(a2)
    addiu a0, a0, -0x1
    lb v0, 0x1(a2)
    sb v1, 0x0(a1)
    sb v0, 0x1(a1)
    addiu a2, a2, 0x2
    bgtz a0, L003647F0
    addiu a1, a1, 0x2
    lui a2, 0x76
    addiu a1, sp, 0x80
    addiu a2, a2, 0x680
    addiu a0, zero, 0x20
L00364820:
    lb v1, 0x0(a2)
    addiu a0, a0, -0x1
    lb v0, 0x1(a2)
    sb v1, 0x0(a1)
    sb v0, 0x1(a1)
    addiu a2, a2, 0x2
    bgtz a0, L00364820
    addiu a1, a1, 0x2
    b L00364ACC
    daddu s2, zero, zero
L00364848:
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0xC0
    addiu a0, sp, 0x308
    addiu a1, sp, 0x318
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lui a1, 0x7F
    addiu a0, sp, 0x308
    jal func_001F5230
    addiu a1, a1, -0x5050
    xor s1, v0, zero
    addiu a0, sp, 0x308
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sltiu s1, s1, 0x1
    addiu a0, sp, 0x318
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    bnel s1, zero, L00364ADC
    addiu a0, sp, 0x238
    addiu a0, sp, 0x2F8
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0xC0
    addiu a0, sp, 0x2E8
    addiu a1, sp, 0x2F8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lui a2, 0x7F
    addiu a0, sp, 0x2D8
    addiu a1, sp, 0x2E8
    jal func_001F5340
    addiu a2, a2, -0x5050
    ldr a1, 0x2DC(sp)
    ldl a1, 0x2E3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper3
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    dsll32 s1, v0, 16
    jal func_00119B70
    dsra32 s1, s1, 16
    sll v0, s0, 1
    addiu a0, sp, 0x2D8
    addu v0, s4, v0
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sh s1, 0xC(v0)
    addiu a0, sp, 0x2E8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2F8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2C8
    daddu a1, s3, zero
    addiu a2, sp, 0xC0
    jal func_001F5340
    addiu s0, s0, 0x1
    addiu a0, sp, 0x2B8
    addiu a1, sp, 0x2C8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lui a1, 0x7F
    addiu a0, sp, 0x2B8
    jal func_001F5230
    addiu a1, a1, -0x5048
    xor s1, v0, zero
    addiu a0, sp, 0x2B8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sltiu s1, s1, 0x1
    addiu a0, sp, 0x2C8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    bnel s1, zero, L00364ACC
    addiu s2, s2, 0x1
    addiu a0, sp, 0x2A8
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0xC0
    addiu a0, sp, 0x298
    addiu a1, sp, 0x2A8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lui a2, 0x7F
    addiu a0, sp, 0x288
    addiu a1, sp, 0x298
    jal func_001F5340
    addiu a2, a2, -0x5048
    jal SqObject_GetSize
    addiu a0, sp, 0x288
    daddu s5, v0, zero
    addiu a0, sp, 0x288
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x298
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2A8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L00364ABC
    daddu s1, zero, zero
L00364A00:
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0xC0
    addiu a0, sp, 0x268
    addiu a1, sp, 0x278
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lui a2, 0x7F
    addiu a0, sp, 0x258
    addiu a1, sp, 0x268
    jal func_001F5340
    addiu a2, a2, -0x5048
    addiu a0, sp, 0x248
    addiu a1, sp, 0x258
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    ldr a1, 0x24C(sp)
    ldl a1, 0x253(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper3
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    dsll32 s6, v0, 16
    jal func_00119B70
    dsra32 s6, s6, 16
    sll v0, s0, 1
    addiu a0, sp, 0x248
    addu v0, s4, v0
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sh s6, 0xC(v0)
    addiu a0, sp, 0x258
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x268
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x278
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
    addiu s1, s1, 0x1
L00364ABC:
    slt v0, s1, s5
    bnel v0, zero, L00364A00
    addiu a0, sp, 0x278
    addiu s2, s2, 0x1
L00364ACC:
    slti v0, s2, 0x3000
    bnel v0, zero, L00364848
    addiu a0, sp, 0x318
    addiu a0, sp, 0x238
L00364ADC:
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0x80
    addiu a0, sp, 0x228
    addiu a1, sp, 0x238
    jal SquirrelObject_GetValueInt
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, sp, 0x228
    jal func_001F5230
    addiu a1, a1, -0x5040
    xori v0, v0, 0x1
    addiu a0, sp, 0x228
    sltiu s0, v0, 0x1
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x238
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beql s0, zero, L00364BD8
    addiu a0, sp, 0x1E8
    addiu a0, sp, 0x218
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0x80
    addiu a0, sp, 0x208
    addiu a1, sp, 0x218
    jal SquirrelObject_GetValueInt
    daddu a2, zero, zero
    lui a2, 0x7F
    addiu a0, sp, 0x1F8
    addiu a1, sp, 0x208
    jal func_001F5340
    addiu a2, a2, -0x5040
    ldr a1, 0x1FC(sp)
    ldl a1, 0x203(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper3
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    dsll32 s0, v0, 16
    jal func_00119B70
    dsra32 s0, s0, 16
    dsll32 v1, s0, 16
    lui v0, 0x1
    dsra32 v1, v1, 16
    addu v0, s4, v0
    addiu a0, sp, 0x1F8
    sw v1, -0x5FF4(v0)
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x208
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x218
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1E8
L00364BD8:
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0x80
    addiu a0, sp, 0x1D8
    addiu a1, sp, 0x1E8
    jal SquirrelObject_GetValueInt
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, sp, 0x1D8
    jal func_001F5230
    addiu a1, a1, -0x5038
    xori v0, v0, 0x1
    addiu a0, sp, 0x1D8
    sltiu s0, v0, 0x1
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1E8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beql s0, zero, L00364CD4
    addiu a0, sp, 0x198
    addiu a0, sp, 0x1C8
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0x80
    addiu a0, sp, 0x1B8
    addiu a1, sp, 0x1C8
    jal SquirrelObject_GetValueInt
    daddu a2, zero, zero
    lui a2, 0x7F
    addiu a0, sp, 0x1A8
    addiu a1, sp, 0x1B8
    jal func_001F5340
    addiu a2, a2, -0x5038
    ldr a1, 0x1AC(sp)
    ldl a1, 0x1B3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper3
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    dsll32 s0, v0, 16
    jal func_00119B70
    dsra32 s0, s0, 16
    dsll32 v1, s0, 16
    lui v0, 0x1
    dsra32 v1, v1, 16
    addu v0, s4, v0
    addiu a0, sp, 0x1A8
    sw v1, -0x5FF0(v0)
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1B8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1C8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x198
L00364CD4:
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0x80
    addiu a0, sp, 0x188
    addiu a1, sp, 0x198
    jal SquirrelObject_GetValueInt
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, sp, 0x188
    jal func_001F5230
    addiu a1, a1, -0x5030
    xori v0, v0, 0x1
    addiu a0, sp, 0x188
    sltiu s0, v0, 0x1
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x198
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beql s0, zero, L00364DD0
    addiu a0, sp, 0x148
    addiu a0, sp, 0x178
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0x80
    addiu a0, sp, 0x168
    addiu a1, sp, 0x178
    jal SquirrelObject_GetValueInt
    daddu a2, zero, zero
    lui a2, 0x7F
    addiu a0, sp, 0x158
    addiu a1, sp, 0x168
    jal func_001F5340
    addiu a2, a2, -0x5030
    ldr a1, 0x15C(sp)
    ldl a1, 0x163(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper3
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    dsll32 s0, v0, 16
    jal func_00119B70
    dsra32 s0, s0, 16
    dsll32 v1, s0, 16
    lui v0, 0x1
    dsra32 v1, v1, 16
    addu v0, s4, v0
    addiu a0, sp, 0x158
    sw v1, -0x5FEC(v0)
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x168
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x178
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x148
L00364DD0:
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0x80
    addiu a0, sp, 0x138
    addiu a1, sp, 0x148
    jal SquirrelObject_GetValueInt
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, sp, 0x138
    jal func_001F5230
    addiu a1, a1, -0x5028
    xori v0, v0, 0x1
    addiu a0, sp, 0x138
    sltiu s0, v0, 0x1
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x148
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beql s0, zero, L00364ECC
    ld ra, 0x70(sp)
    daddu a1, s3, zero
    addiu a0, sp, 0x128
    jal func_001F5340
    addiu a2, sp, 0x80
    addiu a0, sp, 0x118
    addiu a1, sp, 0x128
    jal SquirrelObject_GetValueInt
    daddu a2, zero, zero
    lui a2, 0x7F
    addiu a0, sp, 0x108
    addiu a1, sp, 0x118
    jal func_001F5340
    addiu a2, a2, -0x5028
    ldr a1, 0x10C(sp)
    ldl a1, 0x113(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper3
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    dsll32 s0, v0, 16
    jal func_00119B70
    dsra32 s0, s0, 16
    dsll32 v1, s0, 16
    lui v0, 0x1
    dsra32 v1, v1, 16
    addu v0, s4, v0
    addiu a0, sp, 0x108
    sw v1, -0x5FE8(v0)
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x118
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x128
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x70(sp)
L00364ECC:
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x340
}
#pragma schedule on
/* CNutsSce_vfunc00 was func_003647B0 (address 0x003647B0); evidence: analysis/naming/names.csv */
