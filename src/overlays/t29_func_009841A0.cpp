#include "common.h"
struct VC { f32 x, y, z; int w; VC(f32 a, f32 b, f32 c) { x = a; y = b; z = c; w = 0; } };
extern "C" void func_001FA490(void* d, const void* s);
struct UnkMtx44 { f32 m[4][4]; UnkMtx44() {} UnkMtx44(const UnkMtx44& o) { func_001FA490(this, &o); } };
struct B { char b[16]; B() {} };
struct Node { u8 u0[0x70]; f32 u70, u74, u78; u8 p[0x84 - 0x7C]; f32 u84, u88, u8C; };
struct CO_0098D2F0_0098F3A0 {
    char pad[0xC];
    CO_0098D2F0_0098F3A0(const char* s);
    ~CO_0098D2F0_0098F3A0();
};
struct T { u8 u0[0x4D0]; UnkMtx44 u4D0; u8 p0[0x594 - 0x510]; void* u594; };
struct Blk { s32 id[3]; u8 p0[4]; UnkMtx44 m[3]; char* p[3]; s32 h[3]; s32 e[3]; };
extern void* D_00872F58;
extern f32 D_008711E0;
extern "C" char D_009978E0[];
extern "C" s32 func_001FE690(const B&);
extern "C" s32 Bitset128_ConstructWithBit(const B&, s32);
extern "C" s32 func_001FEE70(s32, s32);
extern "C" s32 func_0039CCA0(void*, const char*);
extern "C" Node* func_0039CD50(void*, s32);
extern "C" void func_0039CCB0(void*, s32, UnkMtx44*, UnkMtx44*);
extern "C" void func_001FA0D0(UnkMtx44*, f32, f32, f32);
extern "C" char* func_00552A30(void*, int, int);
extern "C" char* hkpBoxShape_Construct(char*, VC, f32);
extern "C" s32 func_0023AD70(T*, const CO_0098D2F0_0098F3A0&, char*, s32, UnkMtx44*);
extern "C" void func_0023B100(T*, s32, s32, s32);
extern "C" void func_009841A0(T* t, const char** names, Blk* b) {
    for (s32 i = 0; i < 3; i++) {
        b->id[i] = func_0039CCA0(t->u594, names[i]);
        Node* n = func_0039CD50(t->u594, b->id[i]);
        VC c(n->u84, n->u88, n->u8C);
        func_0039CCB0(t->u594, b->id[i], &b->m[i], &t->u4D0);
        UnkMtx44 m(b->m[i]);
        func_001FA0D0(&m, n->u70, n->u74, n->u78);
        char* p = func_00552A30(D_00872F58, 0x30, 0x26);
        *(s16*)(p + 4) = 0x30;
        if (p) p = hkpBoxShape_Construct(p, c, D_008711E0);
        b->p[i] = p;
        {
            CO_0098D2F0_0098F3A0 s(D_009978E0);
            b->h[i] = func_0023AD70(t, s, b->p[i], func_001FEE70(func_001FE690(B()), Bitset128_ConstructWithBit(B(), 0x10)), &m);
        }
        b->e[i] = -1;
        func_0023B100(t, 0, b->h[i], 0);
    }
}
