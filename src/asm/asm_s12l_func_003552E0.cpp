/* ASM FALLBACK: no C attempt: ldl/ldr unaligned doubleword loads */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void sq_gettypetag(void);
extern "C" void sq_setinstanceup(void);
extern "C" void func_00119AD0(void);
extern "C" void func_00119B70(void);
extern "C" void func_0011A930(void);
extern "C" void sq_pushobject(void);
extern "C" void func_0011AB60(void);
extern "C" void sq_setreleasehook(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_ConstructFromHandle(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SqObject_RawSetStringObject(void);
extern "C" void SqObject_RawSetIntUserPointer(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5340(void);
extern "C" void func_001F5B10(void);
extern "C" void func_00224C90(void);
extern "C" void sq_getinstanceup_Wrapper6(void);
extern "C" void func_002E2A80(void);
extern "C" void func_0030A720(void);
extern "C" void func_0033F5D0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CConverseSq_SqCtor(void) {
    addiu sp, sp, -0x100
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00119AD0
    sq s0, 0x0(sp)
    addiu a1, zero, 0x2
    bnel v0, a1, L00355730
    addiu v0, zero, -0x1
    jal sq_getinstanceup_Wrapper6
    daddu a0, s2, zero
    beql v0, zero, L00355330
    daddu v0, zero, zero
    daddu a0, s2, zero
    jal func_00224C90
    addiu a1, zero, 0x2
    daddu s1, v0, zero
    daddiu v0, zero, 0x1
L00355330:
    beql v0, zero, L00355530
    addiu a0, sp, 0xFC
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beqz v0, L003553D4
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L003553A0
    daddu a0, s1, zero
    lb v0, -0x5328(gp)
    bnez v0, L00355390
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x6AD0
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L00355390:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    daddu a0, s1, zero
L003553A0:
    jal func_002E2A80
    nop
    lw a0, -0x5298(gp)
    daddu s1, v0, zero
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a1, s1, zero
    daddu a2, v0, zero
    jal func_0033F5D0
    daddu a0, s0, zero
    lui v0, 0x85
    addiu v0, v0, 0x4AB0
    sw v0, 0x1C(s0)
L003553D4:
    jal func_00119AD0
    daddu a0, s2, zero
    blezl v0, L00355400
    lw v1, 0xBC(sp)
    jal func_0011AB60
    addiu a0, sp, 0xB8
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0xB8
    lw v1, 0xBC(sp)
L00355400:
    lw v0, 0xB8(sp)
    sw v1, 0xDC(sp)
    sw v0, 0xD8(sp)
    ld a1, 0xD8(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0xE0
    jal func_001F5B10
    addiu a0, sp, 0xA8
    lui a1, 0x35
    addiu a0, sp, 0xA8
    addiu a1, a1, 0x2100
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7F
    addiu a0, sp, 0xE0
    addiu a1, a1, -0x6698
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0xA8
    lui a2, 0x7F
    addiu a0, sp, 0x98
    addiu a1, sp, 0xE0
    jal func_001F5340
    addiu a2, a2, -0x66A0
    jal SqObject_GetSize
    addiu a0, sp, 0x98
    daddu s1, v0, zero
    slti at, s1, 0x2
    bnel at, zero, L003554E4
    addiu a0, sp, 0x98
    b L003554D0
    daddu s3, zero, zero
L0035547C:
    addiu a1, sp, 0x98
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x8C(sp)
    ldl a1, 0x93(sp)
    jal sq_pushobject
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0xF0
    lw a1, 0xF0(sp)
    addiu a0, sp, 0xA8
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s2, zero
    addiu a0, sp, 0x88
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L003554D0:
    addiu v0, s1, -0x1
    slt v0, s3, v0
    bnel v0, zero, L0035547C
    addiu a0, sp, 0x88
    addiu a0, sp, 0x98
L003554E4:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s0, zero
    daddu a0, s2, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x35
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, 0x5750
    addiu a0, sp, 0xE0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L00355730
    addiu v0, zero, 0x1
L00355530:
    daddu a1, s2, zero
    jal func_0030A720
    addiu a2, zero, 0x2
    beqz v0, L0035572C
    nop
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beqz v0, L003555D0
    daddu s1, v0, zero
    lw v0, -0x5298(gp)
    bnez v0, L003555A8
    lw s0, 0xFC(sp)
    lb v0, -0x5328(gp)
    bnez v0, L0035559C
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x6AD0
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0035559C:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
L003555A8:
    lw a0, -0x5298(gp)
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a1, s0, zero
    daddu a2, v0, zero
    jal func_0033F5D0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu v0, v0, 0x4AB0
    sw v0, 0x1C(s1)
L003555D0:
    jal func_00119AD0
    daddu a0, s2, zero
    blezl v0, L003555FC
    lw v1, 0x84(sp)
    jal func_0011AB60
    addiu a0, sp, 0x80
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0x80
    lw v1, 0x84(sp)
L003555FC:
    lw v0, 0x80(sp)
    sw v1, 0xC4(sp)
    sw v0, 0xC0(sp)
    ld a1, 0xC0(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0xC8
    jal func_001F5B10
    addiu a0, sp, 0x70
    lui a1, 0x35
    addiu a0, sp, 0x70
    addiu a1, a1, 0x2100
    jal SqObject_RawSetIntUserPointer
    daddu a2, s1, zero
    lui a1, 0x7F
    addiu a0, sp, 0xC8
    addiu a1, a1, -0x6698
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0x70
    lui a2, 0x7F
    addiu a0, sp, 0x60
    addiu a1, sp, 0xC8
    jal func_001F5340
    addiu a2, a2, -0x66A0
    jal SqObject_GetSize
    addiu a0, sp, 0x60
    daddu s0, v0, zero
    slti at, s0, 0x2
    bnel at, zero, L003556E0
    addiu a0, sp, 0x60
    b L003556CC
    daddu s3, zero, zero
L00355678:
    addiu a1, sp, 0x60
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x54(sp)
    ldl a1, 0x5B(sp)
    jal sq_pushobject
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0xEC
    lw a1, 0xEC(sp)
    addiu a0, sp, 0x70
    jal SqObject_RawSetIntUserPointer
    daddu a2, s1, zero
    jal func_00119B70
    daddu a0, s2, zero
    addiu a0, sp, 0x50
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L003556CC:
    addiu v0, s0, -0x1
    slt v0, s3, v0
    bnel v0, zero, L00355678
    addiu a0, sp, 0x50
    addiu a0, sp, 0x60
L003556E0:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x70
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s1, zero
    daddu a0, s2, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x35
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, 0x5750
    addiu a0, sp, 0xC8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L00355730
    addiu v0, zero, 0x1
L0035572C:
    addiu v0, zero, -0x1
L00355730:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on
/* CConverseSq_SqCtor was func_003552E0 (address 0x003552E0); evidence: analysis/naming/names.csv */
