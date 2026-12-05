/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_00100740(void);
#pragma schedule off
extern "C" asm void func_00365FA0(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a1, zero
    sq s0, 0x0(sp)
    lui a1, 0x7F
    daddu s0, a2, zero
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4FC0
    bnel v0, zero, L00365FD8
    lui a1, 0x7F
    b L00366B2C
    sw zero, 0x0(s0)
L00365FD8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4FB8
    bnel v0, zero, L00365FF8
    lui a1, 0x7F
    addiu v1, zero, 0x1
    b L00366B2C
    sw v1, 0x0(s0)
L00365FF8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4FB0
    bnel v0, zero, L00366018
    lui a1, 0x7F
    addiu v1, zero, 0x2
    b L00366B2C
    sw v1, 0x0(s0)
L00366018:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4FA8
    bnel v0, zero, L00366038
    lui a1, 0x7F
    addiu v1, zero, 0x4
    b L00366B2C
    sw v1, 0x0(s0)
L00366038:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4F98
    bnel v0, zero, L00366058
    lui a1, 0x7F
    addiu v1, zero, 0x5
    b L00366B2C
    sw v1, 0x0(s0)
L00366058:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4F88
    bnel v0, zero, L00366078
    lui a1, 0x7F
    addiu v1, zero, 0x6
    b L00366B2C
    sw v1, 0x0(s0)
L00366078:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4F78
    bnel v0, zero, L00366098
    lui a1, 0x7F
    addiu v1, zero, 0x7
    b L00366B2C
    sw v1, 0x0(s0)
L00366098:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4F68
    bnel v0, zero, L003660B8
    lui a1, 0x7F
    addiu v1, zero, 0x8
    b L00366B2C
    sw v1, 0x0(s0)
L003660B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4F58
    bnel v0, zero, L003660D8
    lui a1, 0x7F
    addiu v1, zero, 0x9
    b L00366B2C
    sw v1, 0x0(s0)
L003660D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4F48
    bnel v0, zero, L003660F8
    lui a1, 0x7F
    addiu v1, zero, 0xA
    b L00366B2C
    sw v1, 0x0(s0)
L003660F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4F30
    bnel v0, zero, L00366118
    lui a1, 0x7F
    addiu v1, zero, 0xB
    b L00366B2C
    sw v1, 0x0(s0)
L00366118:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4F18
    bnel v0, zero, L00366138
    lui a1, 0x7F
    addiu v1, zero, 0xC
    b L00366B2C
    sw v1, 0x0(s0)
L00366138:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4F08
    bnel v0, zero, L00366158
    lui a1, 0x7F
    addiu v1, zero, 0xD
    b L00366B2C
    sw v1, 0x0(s0)
L00366158:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4EF8
    bnel v0, zero, L00366178
    lui a1, 0x7F
    addiu v1, zero, 0xE
    b L00366B2C
    sw v1, 0x0(s0)
L00366178:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4EE8
    bnel v0, zero, L00366198
    lui a1, 0x7F
    addiu v1, zero, 0xF
    b L00366B2C
    sw v1, 0x0(s0)
L00366198:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4ED8
    bnel v0, zero, L003661B8
    lui a1, 0x7F
    addiu v1, zero, 0x10
    b L00366B2C
    sw v1, 0x0(s0)
L003661B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4EC8
    bnel v0, zero, L003661D8
    lui a1, 0x7F
    addiu v1, zero, 0x11
    b L00366B2C
    sw v1, 0x0(s0)
L003661D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4EB8
    bnel v0, zero, L003661F8
    lui a1, 0x7F
    addiu v1, zero, 0x12
    b L00366B2C
    sw v1, 0x0(s0)
L003661F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4EA8
    bnel v0, zero, L00366218
    lui a1, 0x7F
    addiu v1, zero, 0x13
    b L00366B2C
    sw v1, 0x0(s0)
L00366218:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4E98
    bnel v0, zero, L00366238
    lui a1, 0x7F
    addiu v1, zero, 0x14
    b L00366B2C
    sw v1, 0x0(s0)
L00366238:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4E88
    bnel v0, zero, L00366258
    lui a1, 0x7F
    addiu v1, zero, 0x15
    b L00366B2C
    sw v1, 0x0(s0)
L00366258:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4E78
    bnel v0, zero, L00366278
    lui a1, 0x7F
    addiu v1, zero, 0x16
    b L00366B2C
    sw v1, 0x0(s0)
L00366278:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4E68
    bnel v0, zero, L00366298
    lui a1, 0x7F
    addiu v1, zero, 0x17
    b L00366B2C
    sw v1, 0x0(s0)
L00366298:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4E50
    bnel v0, zero, L003662B8
    lui a1, 0x7F
    addiu v1, zero, 0x18
    b L00366B2C
    sw v1, 0x0(s0)
L003662B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4E30
    bnel v0, zero, L003662D8
    lui a1, 0x7F
    addiu v1, zero, 0x19
    b L00366B2C
    sw v1, 0x0(s0)
L003662D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4E10
    bnel v0, zero, L003662F8
    lui a1, 0x7F
    addiu v1, zero, 0x1A
    b L00366B2C
    sw v1, 0x0(s0)
L003662F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4DF0
    bnel v0, zero, L00366318
    lui a1, 0x7F
    addiu v1, zero, 0x1B
    b L00366B2C
    sw v1, 0x0(s0)
L00366318:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4DD0
    bnel v0, zero, L00366338
    lui a1, 0x7F
    addiu v1, zero, 0x1C
    b L00366B2C
    sw v1, 0x0(s0)
L00366338:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4DB0
    bnel v0, zero, L00366358
    lui a1, 0x7F
    addiu v1, zero, 0x1D
    b L00366B2C
    sw v1, 0x0(s0)
L00366358:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4D90
    bnel v0, zero, L00366378
    lui a1, 0x7F
    addiu v1, zero, 0x1E
    b L00366B2C
    sw v1, 0x0(s0)
L00366378:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4D70
    bnel v0, zero, L00366398
    lui a1, 0x7F
    addiu v1, zero, 0x1F
    b L00366B2C
    sw v1, 0x0(s0)
L00366398:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4D50
    bnel v0, zero, L003663B8
    lui a1, 0x7F
    addiu v1, zero, 0x20
    b L00366B2C
    sw v1, 0x0(s0)
L003663B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4D30
    bnel v0, zero, L003663D8
    lui a1, 0x7F
    addiu v1, zero, 0x21
    b L00366B2C
    sw v1, 0x0(s0)
L003663D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4D10
    bnel v0, zero, L003663F8
    lui a1, 0x7F
    addiu v1, zero, 0x22
    b L00366B2C
    sw v1, 0x0(s0)
L003663F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4CF0
    bnel v0, zero, L00366418
    lui a1, 0x7F
    addiu v1, zero, 0x23
    b L00366B2C
    sw v1, 0x0(s0)
L00366418:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4CD8
    bnel v0, zero, L00366438
    lui a1, 0x7F
    addiu v1, zero, 0x24
    b L00366B2C
    sw v1, 0x0(s0)
L00366438:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4CC8
    bnel v0, zero, L00366458
    lui a1, 0x7F
    addiu v1, zero, 0x25
    b L00366B2C
    sw v1, 0x0(s0)
L00366458:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4CB8
    bnel v0, zero, L00366478
    lui a1, 0x7F
    addiu v1, zero, 0x26
    b L00366B2C
    sw v1, 0x0(s0)
L00366478:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4CA8
    bnel v0, zero, L00366498
    lui a1, 0x7F
    addiu v1, zero, 0x27
    b L00366B2C
    sw v1, 0x0(s0)
L00366498:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4CA0
    bnel v0, zero, L003664B8
    lui a1, 0x7F
    addiu v1, zero, 0x28
    b L00366B2C
    sw v1, 0x0(s0)
L003664B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4C90
    bnel v0, zero, L003664D8
    lui a1, 0x7F
    addiu v1, zero, 0x29
    b L00366B2C
    sw v1, 0x0(s0)
L003664D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4C80
    bnel v0, zero, L003664F8
    lui a1, 0x7F
    addiu v1, zero, 0x2A
    b L00366B2C
    sw v1, 0x0(s0)
L003664F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4C70
    bnel v0, zero, L00366518
    lui a1, 0x7F
    addiu v1, zero, 0x2B
    b L00366B2C
    sw v1, 0x0(s0)
L00366518:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4C60
    bnel v0, zero, L00366538
    lui a1, 0x7F
    addiu v1, zero, 0x2C
    b L00366B2C
    sw v1, 0x0(s0)
L00366538:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4C50
    bnel v0, zero, L00366558
    lui a1, 0x7F
    addiu v1, zero, 0x2D
    b L00366B2C
    sw v1, 0x0(s0)
L00366558:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4C40
    bnel v0, zero, L00366578
    lui a1, 0x7F
    addiu v1, zero, 0x2E
    b L00366B2C
    sw v1, 0x0(s0)
L00366578:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4C30
    bnel v0, zero, L00366598
    lui a1, 0x7F
    addiu v1, zero, 0x2F
    b L00366B2C
    sw v1, 0x0(s0)
L00366598:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4C28
    bnel v0, zero, L003665B8
    lui a1, 0x7F
    addiu v1, zero, 0x30
    b L00366B2C
    sw v1, 0x0(s0)
L003665B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4C18
    bnel v0, zero, L003665D8
    lui a1, 0x7F
    addiu v1, zero, 0x31
    b L00366B2C
    sw v1, 0x0(s0)
L003665D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4C08
    bnel v0, zero, L003665F8
    lui a1, 0x7F
    addiu v1, zero, 0x32
    b L00366B2C
    sw v1, 0x0(s0)
L003665F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4BF8
    bnel v0, zero, L00366618
    lui a1, 0x7F
    addiu v1, zero, 0x33
    b L00366B2C
    sw v1, 0x0(s0)
L00366618:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4BE8
    bnel v0, zero, L00366638
    lui a1, 0x7F
    addiu v1, zero, 0x34
    b L00366B2C
    sw v1, 0x0(s0)
L00366638:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4BD0
    bnel v0, zero, L00366658
    lui a1, 0x7F
    addiu v1, zero, 0x35
    b L00366B2C
    sw v1, 0x0(s0)
L00366658:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4BC0
    bnel v0, zero, L00366678
    lui a1, 0x7F
    addiu v1, zero, 0x36
    b L00366B2C
    sw v1, 0x0(s0)
L00366678:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4BB8
    bnel v0, zero, L00366698
    lui a1, 0x7F
    addiu v1, zero, 0x37
    b L00366B2C
    sw v1, 0x0(s0)
L00366698:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4BB0
    bnel v0, zero, L003666B8
    lui a1, 0x7F
    addiu v1, zero, 0x38
    b L00366B2C
    sw v1, 0x0(s0)
L003666B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4BA8
    bnel v0, zero, L003666D8
    lui a1, 0x7F
    addiu v1, zero, 0x39
    b L00366B2C
    sw v1, 0x0(s0)
L003666D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4BA0
    bnel v0, zero, L003666F8
    lui a1, 0x7F
    addiu v1, zero, 0x3A
    b L00366B2C
    sw v1, 0x0(s0)
L003666F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4B90
    bnel v0, zero, L00366718
    lui a1, 0x7F
    addiu v1, zero, 0x3B
    b L00366B2C
    sw v1, 0x0(s0)
L00366718:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4B70
    bnel v0, zero, L00366738
    lui a1, 0x7F
    addiu v1, zero, 0x3C
    b L00366B2C
    sw v1, 0x0(s0)
L00366738:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4B50
    bnel v0, zero, L00366758
    lui a1, 0x7F
    addiu v1, zero, 0x3D
    b L00366B2C
    sw v1, 0x0(s0)
L00366758:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4B30
    bnel v0, zero, L00366778
    lui a1, 0x7F
    addiu v1, zero, 0x3E
    b L00366B2C
    sw v1, 0x0(s0)
L00366778:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4B10
    bnel v0, zero, L00366798
    lui a1, 0x7F
    addiu v1, zero, 0x3F
    b L00366B2C
    sw v1, 0x0(s0)
L00366798:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4AF0
    bnel v0, zero, L003667B8
    lui a1, 0x7F
    addiu v1, zero, 0x40
    b L00366B2C
    sw v1, 0x0(s0)
L003667B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4AE0
    bnel v0, zero, L003667D8
    lui a1, 0x7F
    addiu v1, zero, 0x41
    b L00366B2C
    sw v1, 0x0(s0)
L003667D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4AC0
    bnel v0, zero, L003667F8
    lui a1, 0x7F
    addiu v1, zero, 0x42
    b L00366B2C
    sw v1, 0x0(s0)
L003667F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4AA0
    bnel v0, zero, L00366818
    lui a1, 0x7F
    addiu v1, zero, 0x43
    b L00366B2C
    sw v1, 0x0(s0)
L00366818:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4A80
    bnel v0, zero, L00366838
    lui a1, 0x7F
    addiu v1, zero, 0x44
    b L00366B2C
    sw v1, 0x0(s0)
L00366838:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4A60
    bnel v0, zero, L00366858
    lui a1, 0x7F
    addiu v1, zero, 0x45
    b L00366B2C
    sw v1, 0x0(s0)
L00366858:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4A40
    bnel v0, zero, L00366878
    lui a1, 0x7F
    addiu v1, zero, 0x46
    b L00366B2C
    sw v1, 0x0(s0)
L00366878:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4A20
    bnel v0, zero, L00366898
    lui a1, 0x7F
    addiu v1, zero, 0x47
    b L00366B2C
    sw v1, 0x0(s0)
L00366898:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4A00
    bnel v0, zero, L003668B8
    lui a1, 0x7F
    addiu v1, zero, 0x48
    b L00366B2C
    sw v1, 0x0(s0)
L003668B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x49E0
    bnel v0, zero, L003668D8
    lui a1, 0x7F
    addiu v1, zero, 0x49
    b L00366B2C
    sw v1, 0x0(s0)
L003668D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x49C0
    bnel v0, zero, L003668F8
    lui a1, 0x7F
    addiu v1, zero, 0x4A
    b L00366B2C
    sw v1, 0x0(s0)
L003668F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x49A0
    bnel v0, zero, L00366918
    lui a1, 0x7F
    addiu v1, zero, 0x4B
    b L00366B2C
    sw v1, 0x0(s0)
L00366918:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4980
    bnel v0, zero, L00366938
    lui a1, 0x7F
    addiu v1, zero, 0x4C
    b L00366B2C
    sw v1, 0x0(s0)
L00366938:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4968
    bnel v0, zero, L00366958
    lui a1, 0x7F
    addiu v1, zero, 0x4D
    b L00366B2C
    sw v1, 0x0(s0)
L00366958:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4958
    bnel v0, zero, L00366978
    lui a1, 0x7F
    addiu v1, zero, 0x4E
    b L00366B2C
    sw v1, 0x0(s0)
L00366978:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4948
    bnel v0, zero, L00366998
    lui a1, 0x7F
    addiu v1, zero, 0x4F
    b L00366B2C
    sw v1, 0x0(s0)
L00366998:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4938
    bnel v0, zero, L003669B8
    lui a1, 0x7F
    addiu v1, zero, 0x50
    b L00366B2C
    sw v1, 0x0(s0)
L003669B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4928
    bnel v0, zero, L003669D8
    lui a1, 0x7F
    addiu v1, zero, 0x51
    b L00366B2C
    sw v1, 0x0(s0)
L003669D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4918
    bnel v0, zero, L003669F8
    lui a1, 0x7F
    addiu v1, zero, 0x52
    b L00366B2C
    sw v1, 0x0(s0)
L003669F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4908
    bnel v0, zero, L00366A18
    lui a1, 0x7F
    addiu v1, zero, 0x53
    b L00366B2C
    sw v1, 0x0(s0)
L00366A18:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x48F8
    bnel v0, zero, L00366A38
    lui a1, 0x7F
    addiu v1, zero, 0x54
    b L00366B2C
    sw v1, 0x0(s0)
L00366A38:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x48E8
    bnel v0, zero, L00366A58
    lui a1, 0x7F
    addiu v1, zero, 0x55
    b L00366B2C
    sw v1, 0x0(s0)
L00366A58:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x48D8
    bnel v0, zero, L00366A78
    lui a1, 0x7F
    addiu v1, zero, 0x56
    b L00366B2C
    sw v1, 0x0(s0)
L00366A78:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x48C8
    bnel v0, zero, L00366A98
    lui a1, 0x7F
    addiu v1, zero, 0x57
    b L00366B2C
    sw v1, 0x0(s0)
L00366A98:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x48B8
    bnel v0, zero, L00366AB8
    lui a1, 0x7F
    addiu v1, zero, 0x58
    b L00366B2C
    sw v1, 0x0(s0)
L00366AB8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x48A0
    bnel v0, zero, L00366AD8
    lui a1, 0x7F
    addiu v1, zero, 0x59
    b L00366B2C
    sw v1, 0x0(s0)
L00366AD8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4880
    bnel v0, zero, L00366AF8
    lui a1, 0x7F
    addiu v1, zero, 0x5A
    b L00366B2C
    sw v1, 0x0(s0)
L00366AF8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4860
    bnel v0, zero, L00366B18
    lui a1, 0x7F
    addiu v1, zero, 0x5B
    b L00366B2C
    sw v1, 0x0(s0)
L00366B18:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4FC8
    addiu v1, zero, 0x5D
    sw v1, 0x0(s0)
L00366B2C:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

