#include "common.h"
struct S32Str { u32 flag; u32 pad; char* p; u32 pad2; };
struct Vv { char b[0x20]; };
extern "C" void func_00332800(S32Str*, void*, s32);
extern "C" void func_00332870(S32Str*, void*, s32);
extern "C" void* func_00218F40(void*, void*, void*);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_000F98C0(void*, void*);
extern "C" void func_00333940(void*, void*, void*, f32, f32);
extern "C" void func_00218D20(void*, void*, void*, void*);
extern "C" void func_000D2760(void*, s32);
#define CS(s) (((s).flag & 1) ? (void*)(s).p : (void*)((char*)&(s) + 1))
extern "C" void func_00333CE0(char* self, s32 idx) {
    int j = idx << 2;
    f32 a = *(f32*)(j + (int)self + 0xDC);
    f32 b = *(f32*)(j + (int)self + 0xFC);
    S32Str s90;
    S32Str s80;
    u32 s70[4];
    u32 s60[4];
    Vv v40;
    func_00332800(&s90, self, idx);
    func_00332870(&s80, self, idx);
    func_000DCC90(s70, func_00218F40(self + 0x1A4, CS(s90), CS(s80)));
    func_000F98C0(s60, s70);
    func_00333940(self, &v40, s60, a, b);
    func_000D2760(s60, -1);
    func_00218D20(self + 0x1A4, CS(s90), CS(s80), &v40);
    func_000D2760(s70, -1);
    func_000D2760(&s80, -1);
    func_000D2760(&s90, -1);
}
