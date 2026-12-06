#include "common.h"
struct VC { f32 x, y, z; int w; VC(f32 a, f32 b, f32 c) { x = a; y = b; z = c; w = 0; } };
struct UnkMtx44 { f32 m[4][4]; };
struct B { char b[16]; B() {} };
struct V3 { f32 x, y, z; };
struct Node { u8 u0[0x70]; f32 u70, u74, u78; u8 p[0x84 - 0x7C]; f32 u84, u88, u8C; };
struct CO_0098D2F0_0098F3A0 {
    char pad[0xC];
    CO_0098D2F0_0098F3A0(const char* s);
    ~CO_0098D2F0_0098F3A0();
};
struct T {
    u8 u0[0x4D0]; UnkMtx44 u4D0; u8 p0[0x594 - 0x510]; void* u594;
    u8 p1[0xA90 - 0x598]; u8 uA90[0x100]; u8 uB90[0x100];
    s32 uC90; u8 p2[0xCA0 - 0xC94]; UnkMtx44 uCA0; char* uCE0; s32 uCE4;
};
extern void* D_00872F58;
extern f32 D_008711E0;
extern "C" V3 D_00997630;
extern "C" char D_00997460[];
extern "C" char D_00997470[];
extern "C" char D_009978B0[];
extern "C" char D_009978C0[];
extern "C" void func_0023AD20(T*);
extern "C" void func_009841A0(T*, const char*, void*);
extern "C" s32 func_001FE860(const B&, s32, s32, s32);
extern "C" s32 func_001FE6E0(const B&);
extern "C" s32 func_001FEE70(s32, s32);
extern "C" s32 func_0039CCA0(void*, const char*);
extern "C" Node* func_0039CD50(void*, s32);
extern "C" void func_0039CCB0(void*, s32, UnkMtx44*, UnkMtx44*);
extern "C" void func_001FA0D0(UnkMtx44*, f32, f32, f32);
extern "C" char* func_00552A30(void*, int, int);
extern "C" char* hkpBoxShape_Construct(char*, VC, f32);
extern "C" s32 func_0023AD70(T*, const CO_0098D2F0_0098F3A0&, char*, s32, UnkMtx44*);
extern "C" void func_0023B100(T*, s32, s32, s32);
extern "C" void func_00984000(T* t) {
    func_0023AD20(t);
    func_009841A0(t, D_00997460, t->uA90);
    func_009841A0(t, D_00997470, t->uB90);
    s32 a = func_001FE860(B(), 0x12, 0x13, 0x20);
    s32 k = func_001FEE70(a, func_001FE6E0(B()));
    t->uC90 = func_0039CCA0(t->u594, D_009978B0);
    Node* n = func_0039CD50(t->u594, t->uC90);
    VC c(n->u84 * D_00997630.x, n->u88 * D_00997630.y, n->u8C * D_00997630.z);
    func_0039CCB0(t->u594, t->uC90, &t->uCA0, &t->u4D0);
    func_001FA0D0(&t->uCA0, n->u70, n->u74, n->u78);
    char* p = func_00552A30(D_00872F58, 0x30, 0x26);
    *(s16*)(p + 4) = 0x30;
    if (p) p = hkpBoxShape_Construct(p, c, D_008711E0);
    t->uCE0 = p;
    {
        CO_0098D2F0_0098F3A0 s(D_009978C0);
        t->uCE4 = func_0023AD70(t, s, t->uCE0, k, &t->uCA0);
    }
    func_0023B100(t, 1, t->uCE4, 0);
}
