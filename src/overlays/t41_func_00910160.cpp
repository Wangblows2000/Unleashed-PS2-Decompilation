#include "common.h"
struct Nd00910160 { u8 pad[0x14]; s32 a14; s32 a18; };
struct CO_000FE1A0_000FD0C0 {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x10];
    CO_000FE1A0_000FD0C0(void* n);
    ~CO_000FE1A0_000FD0C0();
};
class UnkVirt_00910160 { public: virtual void v0(); virtual void v1(); virtual void v2(s32 a); };
extern "C" {
extern u8 D_00978F60[];
extern u8 D_00978F68[];
extern u8 D_00978F70[];
extern u8 D_00978F78[];
void* func_001F7C90(s32 a, s32 b);
Nd00910160* func_000FDA10(void* n, s32 i);
void func_000DA520(void* a, void* b, void* c);
void func_000DA560(void* a, void* b, void* c, void* d);
void func_0039C850(void* p, s32 n, s32 a, s32 b);
void func_0039C910(void* p, s32 i, s32 a, s32 b);
void func_0028FBF0(void* p, s32 a);
void func_0028FEC0(void* p, void* a);
void func_0028FF10(void* p, void* a);
void func_0028FAF0(void* p, s32 a);
void func_0039C140(void* p, s32 a);
void func_0029BE30(void* p, s32 a, u32 b);
void func_0029BBE0(void* p, s32 a);
void func_00913110(void* p, s32 a, s32 b, s32 c, f32 f);
}
extern "C" void func_00910160(u8* self) {
    void* node = func_001F7C90(1, 0x22);
    void* names[2] = { D_00978F60, D_00978F68 };
    ((UnkVirt_00910160*)(self + 0xD70))->v2(func_000FDA10(func_000FDA10(node, 0), 0)->a14);
    ((UnkVirt_00910160*)(self + 0x5A0))->v2(func_000FDA10(func_000FDA10(node, 0), 1)->a14);
    func_000DA560(self + 0x4B0, self + 0x5A0, func_000FDA10(node, 1), names[*(u32*)(self + 0xA04) & 1]);
    func_000DA520(self + 0xEC0, self + 0xD70, func_000FDA10(node, 1));
    CO_000FE1A0_000FD0C0 t(func_000FDA10(node, 2));
    func_0039C850(self + 0x5A0, t.unk1C, t.unk14, 0);
    for (s32 i = 0; i < t.unk1C; i++) {
        s32 b = func_000FDA10(&t, i)->a18;
        func_0039C910(self + 0x5A0, i, func_000FDA10(&t, i)->a14, b);
    }
    *(void**)(self + 0xD68) = self + 0xD70;
    *(void**)(self + 0xD6C) = self + 0xD70;
    *(void**)(self + 0x594) = self + 0x5A0;
    *(void**)(self + 0x598) = self + 0x5A0;
    func_0028FBF0(*(u8**)(self + 0x594) + 0x20, func_000FDA10(func_000FDA10(node, 0), 1)->a14);
    func_0028FEC0(*(u8**)(self + 0x594) + 0x20, D_00978F70);
    func_0028FF10(*(u8**)(self + 0x594) + 0x20, D_00978F78);
    func_0028FAF0(*(u8**)(self + 0x594) + 0x20, 1);
    func_0039C140(*(void**)(self + 0x594), 0);
    {
        CO_000FE1A0_000FD0C0 u(func_000FDA10(func_000FDA10(node, 4), 2));
        func_0029BE30(self + 0xD30, u.unk14, u.unk18);
        func_0029BBE0(self + 0xD30, 1);
    }
    func_00913110(self, 7, 0, 0, 0.2f);
}
