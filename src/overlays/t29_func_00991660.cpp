#include "common.h"
struct VC { f32 x, y, z; int w; VC(f32 a, f32 b, f32 c) { x = a; y = b; z = c; w = 0; } };
struct UnkMtx44 { f32 m[4][4]; };
struct Node { u8 u0[0x70]; f32 u70, u74, u78; u8 p[0x84 - 0x7C]; f32 u84, u88, u8C; };
struct CO_0098D2F0_0098F3A0 {
    char pad[0xC];
    CO_0098D2F0_0098F3A0(const char* s);
    ~CO_0098D2F0_0098F3A0();
};
struct T {
    u8 u0[0xE8]; void* uE8; u8 p0[0x4D0 - 0xEC];
    UnkMtx44 u4D0; u8 p1[0x520 - 0x510]; u8 u520[0x10]; u8 u530[0x10];
    u8 p2[0x6B0 - 0x540]; s32 u62C; u8 p3[0x6C0 - 0x6B4]; UnkMtx44 u6C0; char* u630; s32 u634;
};
extern void* D_00872F58;
extern s32 D_00872FA4;
extern f32 D_008711E0;
extern "C" char D_00998D58[];
extern "C" char D_00998D70[];
extern "C" void func_0023AD20(T*);
extern "C" void func_001FA0A0(UnkMtx44*);
extern "C" void func_001FA0B0(UnkMtx44*, void*);
extern "C" void func_001F9E80(UnkMtx44*, void*);
extern "C" s32 func_000DBC80(void*, const char*);
extern "C" Node* func_000DBD30(void*, s32);
extern "C" void func_000DBC90(void*, s32, UnkMtx44*, UnkMtx44*);
extern "C" void func_001FA0D0(UnkMtx44*, f32, f32, f32);
extern "C" char* func_00552A30(void*, int, int);
extern "C" char* hkpBoxShape_Construct(char*, VC, f32);
extern "C" s32 func_0023AD70(T*, const CO_0098D2F0_0098F3A0&, char*, s32, UnkMtx44*);
extern "C" void func_001FA490(UnkMtx44*, const UnkMtx44*);
extern "C" void func_0023B100(T*, s32, s32, s32);
extern "C" void func_00991660(T* t) {
    func_0023AD20(t);
    func_001FA0A0(&t->u4D0);
    func_001FA0B0(&t->u4D0, t->u520);
    func_001F9E80(&t->u4D0, t->u530);
    t->u62C = func_000DBC80(t->uE8, D_00998D58);
    Node* n = func_000DBD30(t->uE8, t->u62C);
    VC c(n->u84, n->u88, n->u8C);
    UnkMtx44 m;
    func_000DBC90(t->uE8, t->u62C, &t->u6C0, &t->u4D0);
    func_001FA490(&m, &t->u6C0);
    func_001FA0D0(&m, n->u70, n->u74, n->u78);
    char* p = func_00552A30(D_00872F58, 0x30, 0x26);
    *(s16*)(p + 4) = 0x30;
    if (p) p = hkpBoxShape_Construct(p, c, D_008711E0);
    t->u630 = p;
    {
    CO_0098D2F0_0098F3A0 s(D_00998D70);
    t->u634 = func_0023AD70(t, s, t->u630, D_00872FA4, &m);
    }
    func_0023B100(t, 0, t->u634, 0);
}
