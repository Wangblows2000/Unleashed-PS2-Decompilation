/* t26: ENM_NIGH 0x008EF400. Load the model description (resource 0x18, name chosen by flag +0xA00): set up the skeleton at +0x5A0, register its animation entries, publish it at +0x594/+0x598 and configure the render node; roles TENTATIVE. */
#include "common.h"
struct Nd008EF400 { u8 pad[0x14]; s32 a14; s32 a18; };
struct CO_000FE1A0_000FD0C0 {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x4];
    s32 unk1C;
    u8 pad20[0x10];
    CO_000FE1A0_000FD0C0(void* n);
    ~CO_000FE1A0_000FD0C0();
};
class UnkVirt_008EF400 { public: virtual void v0(); virtual void v1(); virtual void v2(s32 a); };
extern "C" {
extern u8 D_00975B40[];
extern u8 D_00975B48[];
void* func_001F7C90(s32 a, s32 b);
Nd008EF400* func_000FDA10(void* n, s32 i);
void func_000DA560(void* a, void* b, void* c, void* d);
extern u8 D_00975B30[];
extern u8 D_00975B38[];
void func_0039C850(void* p, s32 n, s32 a, s32 b);
void func_0039C910(void* p, s32 i, s32 a, s32 b);
void func_0028FBF0(void* p, s32 a);
void func_0028FEC0(void* p, void* a);
void func_0028FF10(void* p, void* a);
void func_0028FAF0(void* p, s32 a);
void func_0039C140(void* p, s32 a);
}
extern "C" void func_008EF400(u8* self) {
    void* node = func_001F7C90(1, 0x18);
    void* names[2] = { D_00975B30, D_00975B38 };
    ((UnkVirt_008EF400*)(self + 0x5A0))->v2(func_000FDA10(func_000FDA10(node, 0), 0)->a14);
    func_000DA560(self + 0x4B0, self + 0x5A0, func_000FDA10(node, 1), names[*(u32*)(self + 0xA00) & 1]);
    CO_000FE1A0_000FD0C0 t(func_000FDA10(node, 2));
    func_0039C850(self + 0x5A0, t.unk1C, t.unk14, 0);
    for (s32 i = 0; i < t.unk1C; i++) {
        s32 b = func_000FDA10(&t, i)->a18;
        func_0039C910(self + 0x5A0, i, func_000FDA10(&t, i)->a14, b);
    }
    *(void**)(self + 0x594) = self + 0x5A0;
    *(void**)(self + 0x598) = self + 0x5A0;
    func_0028FBF0(*(u8**)(self + 0x594) + 0x20, func_000FDA10(func_000FDA10(node, 0), 0)->a14);
    func_0028FEC0(*(u8**)(self + 0x594) + 0x20, D_00975B40);
    func_0028FF10(*(u8**)(self + 0x594) + 0x20, D_00975B48);
    func_0028FAF0(*(u8**)(self + 0x594) + 0x20, 1);
    func_0039C140(*(void**)(self + 0x594), 3);
}
