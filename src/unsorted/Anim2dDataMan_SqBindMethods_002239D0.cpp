// Anim2dDataMan_SqBindMethods (SLUS_218.46, 172 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C5C28[];
extern "C" u8 D_0075D270[];
extern "C" u8 D_007C5C38[];
extern "C" u8 D_0075D280[];
extern "C" u8 D_007C5C40[];
extern "C" u8 D_0075D290[];
extern "C" u8 D_007C5C60[];
extern "C" u8 D_0075D2A0[];
extern "C" u8 D_007C5C78[];
extern "C" u8 D_0075D2B0[];
extern "C" u8 D_007C5C80[];
extern "C" void func_00224630(void*, void*, s32);
extern "C" void func_002243A0(void*, void*, void*);
extern "C" void func_00224110(void*, void*, void*);
extern "C" void func_00223E80(void*, void*, void*);
extern "C" void func_00223B40(void*, void*, void*);
extern "C" s32 func_00223A80(void*, s32);
extern "C" s32 Anim2dDataMan_SqBindMethods() {
    u32 l10[8];
    func_00224630((u8*)&l10, D_007C5C28, 0);
    func_002243A0((u8*)&l10, D_0075D270, D_007C5C38);
    func_00224110((u8*)&l10, D_0075D280, D_007C5C40);
    func_00223E80((u8*)&l10, D_0075D290, D_007C5C60);
    func_00224110((u8*)&l10, D_0075D2A0, D_007C5C78);
    func_00223B40((u8*)&l10, D_0075D2B0, D_007C5C80);
    s32 r6 = func_00223A80((u8*)&l10, -1);
    return r6;
}
/* Anim2dDataMan_SqBindMethods was func_002239D0 (address 0x002239D0); evidence: analysis/naming/names.csv */
