#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_00886A80[];
extern "C" u8 D_008549E0[];
extern "C" u8 D_00854A10[];
extern "C" void TMainTask_Construct(void* self);
extern "C" void TMainTask_Destruct(void* self, s32 flags);
extern "C" s32 func_000E5540(void* self, s32 n);
extern "C" void Gimmick_Construct2(void* self, void* src, s32 a);
extern "C" void func_0034FCA0();
extern "C" void func_00350600(void* self);
extern "C" void func_003506F0(void* self);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" void func_001F80F0(void* self, void* t);
extern "C" void* GimEvilFlame_Construct(u8* self, s32* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00886A80);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(self, src, func_000E5540(D_00872CD8, 8));
    *(void**)(self + 0x1C) = D_008549E0;
    *(void**)(self + 0x48) = D_00854A10;
    *(u8*)(self + 0x170) = 0;
    s32* d = (s32*)(self + 0x174);
    int i = 11;
    do { *d = *src; i--; src++; d++; } while (i > 0);
    *(s32*)(self + 0x1A0) = -1;
    *(s32*)(self + 0x1A4) = -1;
    *(s32*)(self + 0x1A8) = -1;
    *(s32*)(self + 0x1AC) = 0;
    func_0034FCA0();
    func_00350600(self);
    func_003506F0(self);
    func_001F80F0(self, &func_001F9D00(self + 0xC0));
    return self;
}
/* GimEvilFlame_Construct was func_003502A0 (address 0x003502A0); evidence: analysis/naming/names.csv */
