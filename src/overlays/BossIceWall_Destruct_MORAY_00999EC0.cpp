#include "common.h"
extern "C" u8 D_0086CEF0[];
extern "C" u8 D_0086CF20[];
extern "C" u8 D_0086CAC8[];
extern "C" char D_009A6830[];
extern "C" s32 D_0087437C;
extern "C" u8 D_00874378;
extern "C" void func_0099A5A0(char* self);
extern "C" void func_0099A3F0(char* self);
extern "C" void func_009926C0(char* s);
extern "C" void NNTexList_Destruct(char* p, s32 f);
extern "C" void NNObject_Destruct(char* p, s32 f);
extern "C" void Gimmick_Destruct(char* p, s32 f);
extern "C" void func_000D6BF0(char* p);
inline void dv(char* p) { if (p) *(void**)(p + 0xC) = D_0086CAC8; }
inline void d1(char* p) { if (p) dv(p + 0x20); }
extern "C" char* BossIceWall_Destruct_MORAY(char* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_0086CEF0;
        *(void**)(self + 0x48) = D_0086CF20;
        func_0099A5A0(self);
        func_0099A3F0(self);
        if (*(u8*)(self + 0x170)) {
            if (D_0087437C > 0) {
                if (--D_0087437C == 0) {
                    func_009926C0(D_009A6830);
                    D_00874378 = 0;
                }
                self[0x170] = 0;
            }
        }
        d1(self + 0x1F0);
        dv(self + 0x1C0);
        NNTexList_Destruct(self + 0x190, -1);
        NNObject_Destruct(self + 0x174, -1);
        Gimmick_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
