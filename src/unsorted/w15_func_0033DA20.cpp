// func_0033DA20 (SLUS_218.46, 316 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007D5608[];
extern "C" u8 D_007D5610[];
extern "C" u8 D_007D5618[];
extern "C" u8 D_007D5620[];
extern "C" u8 D_007D5628[];
extern "C" u8 D_007D5630[];
extern "C" u8 D_007D5638[];
extern "C" u8 D_007D5640[];
extern "C" u8 D_007D5650[];
extern "C" u8 D_007D5658[];
extern "C" u8 D_007D5670[];
extern "C" u8 D_007D5690[];
extern "C" u8 D_007D56B0[];
extern "C" u8 D_007D56C8[];
extern "C" u8 D_007D56D8[];
extern "C" void MObject_SqRegisterClass(void*);
extern "C" void func_002CB6D0(void*, void*, s32);
extern "C" void func_002CB5F0(void*, void*, s32);
extern "C" void func_002CB580(void*, void*, s32);
extern "C" void func_002CB510(void*, void*, s32);
extern "C" void func_0033F280(void*, void*, s32);
extern "C" s32 func_0023FA00(s32, void*);
extern "C" s32 func_0033DA20(u8* p0) {
    MObject_SqRegisterClass(p0);
    func_002CB6D0(p0 + 0x3C0, D_007D5608, 0);
    func_002CB5F0(p0 + 0xC, D_007D5610, 0);
    func_002CB580(p0 + 0x14, D_007D5618, 0);
    func_002CB510(p0 + 0x8, D_007D5620, 0);
    func_0033F280(p0 + 0x3C8, D_007D5628, 0);
    func_0033F280(p0 + 0x3F8, D_007D5630, 0);
    func_0033F280(p0 + 0x3FC, D_007D5638, 0);
    func_0033F280(p0 + 0x400, D_007D5640, 0);
    func_0033F280(p0 + 0x408, D_007D5650, 0);
    func_0033F280(p0 + 0x40C, D_007D5658, 0);
    func_0023FA00(2, D_007D5670);
    func_0023FA00(4, D_007D5690);
    func_0023FA00(8, D_007D56B0);
    func_0023FA00(0x10, D_007D56C8);
    s32 r15 = func_0023FA00(0, D_007D56D8);
    return r15;
}
