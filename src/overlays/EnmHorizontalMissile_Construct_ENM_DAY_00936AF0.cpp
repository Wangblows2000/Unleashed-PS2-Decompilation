#include "common.h"
extern "C" u8 D_00866130[];
extern "C" u8 D_00866160[];
extern "C" u8 D_008621F8[];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DE0[];
extern "C" u8 D_00948130[];
extern "C" u8 D_00948C60[];
extern "C" void* D_00872D88;
extern "C" s8 D_00873F8C;
extern "C" void Enemy_Construct2(char* self, s32 a, f32 x, f32 y);
extern "C" void DisplayerBase_Construct2(char* p);
extern "C" void func_001F94C0(char* p);
extern "C" void func_001F9760(char* p, const void* s);
extern "C" void func_0067ECC8(char* p, s32 v, s32 n);
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* c);
extern "C" void func_00109F00(void* p, s32 a, char* b);
extern "C" char* func_001F7C90(s32 a, s32 b);
extern "C" char* func_000FDA10(char* p, s32 a);
extern "C" void func_000DA520(char* a, char* b, char* c);
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_00937A40(char* self, void* a, void* b);
class UnkVirt_00936AF0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(s32 a);
};
struct M { u8 b[0x40]; };
extern "C" char* EnmHorizontalMissile_Construct_ENM_DAY(char* self, const void* m, const void* m2, s32 n) {
    Enemy_Construct2(self, 0, 0.0f, 0.0f);
    *(void**)(self + 0x1C) = D_00866130;
    *(void**)(self + 0x48) = D_00866160;
    *(u8*)(self + 0x590) = 0;
    *(s32*)(self + 0x620) = -1;
    *(s32*)(self + 0x624) = 0;
    *(s32*)(self + 0x628) = 0;
    *(s32*)(self + 0x62C) = 0;
    DisplayerBase_Construct2(self + 0x630);
    *(s32*)(self + 0x668) = 1;
    *(s32*)(self + 0x66C) = -1;
    *(void**)(self + 0x67C) = D_008621F8;
    func_001F94C0(self + 0x670);
    *(void**)(self + 0x68C) = D_008621F8;
    func_001F94C0(self + 0x680);
    *(void**)(self + 0x69C) = D_008621F8;
    func_001F94C0(self + 0x690);
    *(void**)(self + 0x6AC) = D_008621F8;
    func_001F94C0(self + 0x6A0);
    *(void**)(self + 0x6BC) = D_008621F8;
    func_001F94C0(self + 0x6B0);
    *(void**)(self + 0x6CC) = D_008621F8;
    func_001F9760(self + 0x6C0, D_007C2DD0);
    *(s32*)(self + 0x6E0) = 0;
    *(void**)(self + 0xA5C) = D_008621F8;
    func_001F9760(self + 0xA50, D_007C2DD0);
    *(s32*)(self + 0xA60) = 1;
    *(s32*)(self + 0x6E4) = -1;
    func_0067ECC8(self + 0x6E8, -1, 0x30);
    *(s32*)(self + 0x65C) = n;
    char* b = self;
    if (self) {
        b = self + 0x20;
    }
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, CMessageManager_Destruct, D_00948C60);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    func_00109F00(D_00872D88, 1, b);
    char* r = func_001F7C90(1, 0x13);
    ((UnkVirt_00936AF0*)(self + 0x370))->v2(*(s32*)(func_000FDA10(func_000FDA10(r, 0), 0) + 0x14));
    func_000DA520(self + 0x4B0, self + 0x370, func_000FDA10(r, 1));
    func_001FA490(self + 0x5A0, m2);
    func_001FA490(self + 0x5E0, m);
    M c;
    M a;
    func_001FA490(&a, D_007C2DE0);
    func_001FA490(&c, m2);
    func_00937A40(self, &c, &a);
    *(f32*)(self + 0x6D8) = 0.28f;
    *(f32*)(self + 0x6DC) = 0.05f;
    *(s32*)(self + 0x6D4) = 0;
    *(s32*)(self + 0x6D0) = 100;
    *(s32*)(self + 0x664) = 0;
    return self;
}
