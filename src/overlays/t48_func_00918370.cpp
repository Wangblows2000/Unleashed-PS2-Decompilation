#include "common.h"
extern "C" u8 D_00865350[];
extern "C" u8 D_00865380[];
extern "C" u8 D_009484D0[];
extern "C" u8 D_00948900[];
extern "C" u8 D_00948130[];
extern "C" u8 D_00948910[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00873FAC;
extern "C" void* D_00872D88;
extern "C" s8 D_00873F8C;
extern "C" s32 D_00872F48;
extern "C" void TMainTask_Construct(void* p);
extern "C" void func_000E4CE0(void* p);
extern "C" void func_00109CD0(void* p);
extern "C" void func_00109D60(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* c);
extern "C" s32 func_000E5540(void* p, s32 n);
extern "C" void func_0023ABD0(char* self, s32 a);
extern "C" void func_000DACB0(char* p);
extern "C" void func_000DA100(char* p);
extern "C" void func_0020EDC0(char* p);
extern "C" void func_000D2930(char* p);
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001FA0A0(char* p);
extern "C" void func_00109F00(void* p, s32 a, char* b);
extern "C" char* func_001F7DA0(s32 a);
extern "C" char* func_000FDA10(char* p, s32 a);
extern "C" void func_000DA520(char* a, char* b, char* c);
extern "C" void func_0020EE70(char* a, char* b, s32 c);
extern "C" void* func_000D6BD0(s32 n);
extern "C" s32 func_001ECFA0(s32 a);
extern "C" void* func_00201E80(void* p, s32 a);
class UnkVirt_00918370 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(s32 a);
};
extern "C" char* func_00918370(char* self, const void* m, const void* m2, f32 x, f32 y) {
    if (!D_00872CD8) {
        if (!D_00873FAC) {
            TMainTask_Construct(D_009484D0);
            func_00539F80(D_009484D0, func_000E4CE0, D_00948900);
            D_00873FAC = 1;
        }
        D_00872CD8 = D_009484D0;
    }
    func_0023ABD0(self, func_000E5540(D_00872CD8, 7));
    *(void**)(self + 0x1C) = D_00865350;
    *(void**)(self + 0x48) = D_00865380;
    func_000DACB0(self + 0x50);
    func_000DA100(self + 0x190);
    func_0020EDC0(self + 0x1A8);
    *(s32*)(self + 0x1B4) = 0;
    func_000D2930(self + 0x1B8);
    func_001FA490(self + 0x1F0, m2);
    func_001FA490(self + 0x230, m);
    *(s32*)(self + 0x2F0) = -1;
    *(s32*)(self + 0x2F4) = 1;
    *(s32*)(self + 0x2F8) = 0;
    *(s32*)(self + 0x2FC) = 0;
    *(s32*)(self + 0x300) = 0;
    *(f32*)(self + 0x304) = x;
    *(f32*)(self + 0x308) = y;
    *(s32*)(self + 0x30C) = -1;
    *(s32*)(self + 0x310) = -1;
    *(s32*)(self + 0x314) = -1;
    *(s16*)(self + 0x318) = 0;
    *(s16*)(self + 0x31A) = 0;
    *(s32*)(self + 0x31C) = 0;
    *(s32*)(self + 0x320) = 0;
    *(s32*)(self + 0x324) = 0;
    *(s32*)(self + 0x32C) = 0;
    *(s32*)(self + 0x330) = -1;
    *(u8*)(self + 0x334) = 0;
    func_001FA0A0(self + 0x270);
    char* r = func_001F7DA0(0);
    ((UnkVirt_00918370*)(self + 0x50))->v2(*(s32*)(func_000FDA10(func_000FDA10(r, 0), 0) + 0x14));
    func_000DA520(self + 0x190, self + 0x50, func_000FDA10(r, 1));
    func_0020EE70(self + 0x1A8, self + 0x50, *(s32*)(func_000FDA10(func_000FDA10(r, 2), 0) + 0x14));
    char* b = self;
    if (self) {
        b = self + 0x20;
    }
    if (!D_00872D88) {
        if (!D_00873F8C) {
            func_00109CD0(D_00948130);
            func_00539F80(D_00948130, func_00109D60, D_00948910);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    func_00109F00(D_00872D88, 1, b);
    void* p = func_000D6BD0(4);
    if (p) {
        p = func_00201E80(p, func_001ECFA0(D_00872F48));
    }
    *(void**)(self + 0x324) = p;
    return self;
}
