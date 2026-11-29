#include "common.h"
struct F4 { f32 x, y, z, w; };
struct F4B { f32 x, y, z, w; char pad[0x30]; };
struct M { f32 m[16]; };
extern "C" void func_00521110(void*, f32, f32, f32);
extern "C" void func_001F8840(void*, void*, void*);
extern "C" void func_001F8A30(void*, void*);
extern "C" void func_001FA500(void*, void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_005188F0(void*, void*);
extern "C" f32 D_007C2DC0[4];
extern "C" void func_001EF3E0(char* s) {
    F4B a; F4 c, b; M e, d;
    func_00521110(&a, *(f32*)(s + 0x70), *(f32*)(s + 0x74), *(f32*)(s + 0x78));
    func_001F8840(&b, s + 0x60, s + 0x100);
    c = b;
    func_001F8A30(&d, &c);
    func_001FA500(&e, &d, &a);
    func_001FA490(s + 0x80, &e);
    func_005188F0(s + 0x80, s + 0x50);
    *(f32*)(s + 0x100) = D_007C2DC0[0];
    *(f32*)(s + 0x104) = D_007C2DC0[1];
    *(f32*)(s + 0x108) = D_007C2DC0[2];
    *(f32*)(s + 0x10C) = D_007C2DC0[3];
}
