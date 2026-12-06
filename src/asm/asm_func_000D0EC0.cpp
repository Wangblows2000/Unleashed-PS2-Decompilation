/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D0230(void);
extern "C" void func_000D0890(void);
extern "C" void func_000D2F60(void);
extern "C" void DisplayerListArray_Create(void);
extern "C" void FileIoSyncManager_CreateInstance(void);
extern "C" void HeapStack_Push(void);
extern "C" void HeapStack_Pop(void);
extern "C" void func_000D7960(void);
extern "C" void func_000D9110(void);
extern "C" void func_000D93F0(void);
extern "C" void func_000D9450(void);
extern "C" void func_000DECE0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E4D50(void);
extern "C" void CVector_Construct11(void);
extern "C" void func_00222930(void);
extern "C" void func_00222990(void);
extern "C" void func_002C03C0(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C2620(void);
extern "C" void func_0034E140(void);
extern "C" void func_00420340(void);
extern "C" void func_00420350(void);
extern "C" void func_004620D0(void);
extern "C" void func_00462120(void);
extern "C" void func_004632F0(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047D8B0(void);
extern "C" void func_004FC2A0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_000D0EC0(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    jal HeapStack_Push
    addiu a0, zero, 0x1
    lw v0, -0x5368(gp)
    bnel v0, zero, L000D0F28
    lw v0, -0x5028(gp)
    lb v0, -0x536C(gp)
    bnez v0, L000D0F18
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x87
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, 0x7218
    addiu v0, zero, 0x1
    sb v0, -0x536C(gp)
L000D0F18:
    lui v0, 0x87
    addiu v0, v0, 0x4500
    sw v0, -0x5368(gp)
    lw v0, -0x5028(gp)
L000D0F28:
    bnez v0, L000D0F78
    nop
    lb v0, -0x532C(gp)
    bnez v0, L000D0F6C
    nop
    lui a0, 0x87
    jal CVector_Construct11
    addiu a0, a0, 0x5D50
    lui a0, 0x87
    lui a1, 0x1F
    lui a2, 0x87
    addiu a0, a0, 0x5D50
    addiu a1, a1, -0x38B0
    jal func_00539F80
    addiu a2, a2, 0x5D40
    addiu v0, zero, 0x1
    sb v0, -0x532C(gp)
L000D0F6C:
    lui v0, 0x87
    addiu v0, v0, 0x5D50
    sw v0, -0x5028(gp)
L000D0F78:
    jal func_000D9110
    nop
    lw v0, -0x5298(gp)
    bnel v0, zero, L000D0FD8
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L000D0FC8
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x87
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x7110
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L000D0FC8:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L000D0FD8:
    jal func_000E4D50
    nop
    jal func_000D0890
    nop
    jal func_000DECE0
    nop
    lw v0, -0x4EF0(gp)
    bnel v0, zero, L000D103C
    lw a0, -0x4EF0(gp)
    lb v0, -0x5324(gp)
    bnel v0, zero, L000D1034
    addiu v0, gp, -0x5320
    jal func_00222930
    addiu a0, gp, -0x5320
    lui a1, 0x22
    lui a2, 0x87
    addiu a0, gp, -0x5320
    addiu a1, a1, 0x2940
    jal func_00539F80
    addiu a2, a2, 0x7198
    addiu v0, zero, 0x1
    sb v0, -0x5324(gp)
    addiu v0, gp, -0x5320
L000D1034:
    sw v0, -0x4EF0(gp)
    lw a0, -0x4EF0(gp)
L000D103C:
    jal func_00222990
    nop
    jal func_000D93F0
    nop
    jal func_000D7960
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L000D10AC
    lw a0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L000D109C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x87
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x71A8
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L000D109C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L000D10AC:
    jal func_002C2620
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L000D110C
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L000D10FC
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x87
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x71A8
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L000D10FC:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L000D110C:
    lw v0, 0x8(v1)
    beqz v0, L000D1174
    nop
    bnel v1, zero, L000D116C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L000D115C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x87
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x71A8
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L000D115C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L000D116C:
    jal func_002C03C0
    lw a0, 0x8(v0)
L000D1174:
    jal FileIoSyncManager_CreateInstance
    nop
    jal func_000D9450
    nop
    jal func_0034E140
    nop
    jal func_004FC2A0
    nop
    jal func_0047D8A0
    nop
    jal func_0047D8B0
    daddu a0, v0, zero
    jal func_00420340
    nop
    jal func_00420350
    daddu a0, v0, zero
    lw v0, -0x530C(gp)
    bnel v0, zero, L000D120C
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L000D11FC
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x87
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, 0x71B8
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L000D11FC:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L000D120C:
    jal DisplayerListArray_Create
    nop
    jal func_004620D0
    nop
    jal func_00462120
    nop
    daddu a0, v0, zero
    jal func_004632F0
    addiu a1, zero, 0x1
    jal HeapStack_Pop
    nop
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}
#pragma schedule on

