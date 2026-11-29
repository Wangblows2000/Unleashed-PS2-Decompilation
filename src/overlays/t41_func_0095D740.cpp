#include "common.h"
struct Nd0095D740 { u8 pad[0x14]; s32 a14; s32 a18; };
struct CO_000FE1A0_000FD0C0 {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x4];
    s32 unk1C;
    u8 pad20[0x10];
    CO_000FE1A0_000FD0C0(void* n);
    ~CO_000FE1A0_000FD0C0();
};
class UnkVirt_0095D740 { public: virtual void v0(); virtual void v1(); virtual void v2(s32 a); };
extern "C" {
extern u8 D_00980BC0[];
extern u8 D_00980BC8[];
extern u8 D_00980BB0[];
extern u8 D_00980BB8[];
void* func_001F7C90(s32 a, s32 b);
Nd0095D740* func_000FDA10(void* n, s32 i);
void func_000DA560(void* a, void* b, void* c, void* d);
void func_0041BBA0(void* p, s32 a, s32 b, s32 c);
void func_0039C850(void* p, s32 n, s32 a, s32 b);
void func_0039C910(void* p, s32 i, s32 a, s32 b);
void func_0028FBF0(void* p, s32 a);
void func_0028FEC0(void* p, void* a);
void func_0028FF10(void* p, void* a);
void func_0028FAF0(void* p, s32 a);
void func_0039C140(void* p, s32 a);
}
extern "C" void func_0095D740(u8* self) {
    void* node = func_001F7C90(1, 0x19);
    void* names[2] = { D_00980BB0, D_00980BB8 };
    ((UnkVirt_0095D740*)(self + 0x5A0))->v2(func_000FDA10(func_000FDA10(node, 0), 0)->a14);
    func_000DA560(self + 0x4B0, self + 0x5A0, func_000FDA10(node, 1), names[*(u32*)(self + 0x9EC) & 1]);
    if (*(s32*)(self + 0x9EC) == 0) {
        if ((*(s32*)(self + 0x9FC) == 1 || *(s32*)(self + 0x9FC) == 2)) {
            func_0041BBA0(self + 0xC30, 0x17, *(s32*)(self + 0x9DC), 1);
        } else {
            func_0041BBA0(self + 0xC30, 0x17, *(s32*)(self + 0x9DC), 0);
        }
    } else {
        if ((*(s32*)(self + 0x9FC) == 1 || *(s32*)(self + 0x9FC) == 2)) {
            func_0041BBA0(self + 0xC30, 0x18, *(s32*)(self + 0x9DC), 1);
        } else {
            func_0041BBA0(self + 0xC30, 0x18, *(s32*)(self + 0x9DC), 0);
        }
    }
    CO_000FE1A0_000FD0C0 t(func_000FDA10(node, 2));
    func_0039C850(self + 0x5A0, t.unk1C, t.unk14, 0);
    for (s32 i = 0; i < t.unk1C; i++) {
        s32 b = func_000FDA10(&t, i)->a18;
        func_0039C910(self + 0x5A0, i, func_000FDA10(&t, i)->a14, b);
    }
    *(void**)(self + 0x594) = self + 0x5A0;
    *(void**)(self + 0x598) = self + 0x5A0;
    func_0028FBF0(*(u8**)(self + 0x594) + 0x20, func_000FDA10(func_000FDA10(node, 0), 0)->a14);
    func_0028FEC0(*(u8**)(self + 0x594) + 0x20, D_00980BC0);
    func_0028FF10(*(u8**)(self + 0x594) + 0x20, D_00980BC8);
    func_0028FAF0(*(u8**)(self + 0x594) + 0x20, 1);
    func_0039C140(*(void**)(self + 0x594), 3);
}
