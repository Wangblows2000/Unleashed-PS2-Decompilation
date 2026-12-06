#include "common.h"
extern "C" u8 D_0084B520[];
extern "C" u8 D_0084B550[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_00850E40[];
extern "C" u8 D_00850E70[];
extern f32 D_007C2DC0[4];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DE0[];
extern "C" void CGameObject3D_Construct(void* s);
extern "C" void func_001F9760(void* s, void* a);
extern "C" void func_001FA490(void* s, void* a);
extern "C" char* CPathObject_Construct(char* s) {
    CGameObject3D_Construct(s);
    *(void**)(s + 0x1C) = D_0084B520;
    *(void**)(s + 0x48) = D_0084B550;
    *(void**)(s + 0x5C) = D_0084A2C0;
    func_001F9760(s + 0x50, D_007C2DD0);
    *(f32*)(s + 0x60) = D_007C2DC0[0];
    *(f32*)(s + 0x64) = D_007C2DC0[1];
    *(f32*)(s + 0x68) = D_007C2DC0[2];
    *(f32*)(s + 0x6C) = D_007C2DC0[3];
    *(void**)(s + 0x7C) = D_0084A2C0;
    *(f32*)(s + 0x70) = 1.0f;
    *(f32*)(s + 0x74) = 1.0f;
    *(f32*)(s + 0x78) = 1.0f;
    func_001FA490(s + 0xC0, D_007C2DE0);
    *(f32*)(s + 0x100) = D_007C2DC0[0];
    *(f32*)(s + 0x104) = D_007C2DC0[1];
    *(f32*)(s + 0x108) = D_007C2DC0[2];
    *(f32*)(s + 0x10C) = D_007C2DC0[3];
    *(void**)(s + 0x1C) = D_00850E40;
    *(void**)(s + 0x48) = D_00850E70;
    return s;
}
/* CPathObject_Construct was func_00241110 (address 0x00241110); evidence: analysis/naming/names.csv */
