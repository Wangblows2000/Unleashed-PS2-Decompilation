#include "common.h"
struct Mgr { char pad[16]; };
extern "C" Mgr D_00877120;
extern "C" Mgr* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00859F70[];
extern "C" u8 D_00859FA0[];
extern "C" s16 D_007FC742[];
extern "C" char D_00897E70[];
extern "C" void func_000E4CE0();
extern "C" void TMainTask_Construct(void* a);
extern "C" void func_00539F80(void* a, void (*b)(), void* c);
extern "C" int func_000E5540(void* a, int b);
extern "C" void func_00108940(void* a, void* b, int c);
extern "C" void func_000DA100(void* a);
extern "C" void func_002F36C0(void* a);
extern "C" void func_00466500(void* a);
extern "C" void func_00466690(void* a);
extern "C" void func_004667D0(void* a);
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* a);
extern "C" void func_001F80F0(void* a, void* b);
class UnkVirt_004661D0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int a, int b); virtual void v20(); virtual void v21(int a, int b); };
struct S56 { int w[14]; };
static inline Mgr* get() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, func_000E4CE0, D_00897E70);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* func_004661D0(char* self, S56* src) {
    func_00108940(self, src, func_000E5540(get(), 8));
    *(void**)(self + 0x1C) = D_00859F70;
    *(void**)(self + 0x48) = D_00859FA0;
    *(u8*)(self + 0x170) = 0;
    *(S56*)(self + 0x174) = *src;
    *(int*)(self + 0x1AC) = 0;
    *(int*)(self + 0x1B0) = 0;
    func_000DA100(self + 0x1B4);
    *(s16*)(self + 0x1CC) = 0;
    *(s16*)(self + 0x1CE) = 0;
    func_002F36C0(self + 0x1D0);
    func_00466500(self);
    func_00466690(self);
    func_004667D0(self);
    {
        C_0084A2C0 t = func_001F9D00(self + 0xC0);
        func_001F80F0(self, &t);
    }
    if (*(s16*)((char*)D_007FC742 + *(int*)(self + 0x1A0) * 24)) ((UnkVirt_004661D0*)self)->v21(4, 0x7D0);
    else ((UnkVirt_004661D0*)self)->v19(2, 0x7D0);
    return self;
}
