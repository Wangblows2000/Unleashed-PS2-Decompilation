#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
struct Self { char p0[0x688]; s32 x688; s32 x68C; s32 x690; char p1[0x1078 - 0x694]; s32 x1078; };
extern u32 D_008710CC;
extern u32 D_008710D0;
extern u32 D_008710D4;
extern u32 D_008710D8;
extern u32 D_008710DC;
extern u32 D_008710E0;
extern u32 D_008710E8;
extern "C" void func_001856E0(Self* s, s32 n);
extern "C" void func_00188B50(Self* s);
extern "C" void func_001E80D0(Self* s);
extern "C" void func_0016E760(Self* s, const CO_000DCC90_000D2760& c);
extern "C" void func_001E3CA0(Self* self, s32 a, s32 b) {
    if (self->x688 == 0) {
        func_001856E0(self, 0x26);
        self->x688 = a;
        self->x68C = b;
        self->x690 = 0;
        func_00188B50(self);
        func_001E80D0(self);
        self->x1078 = 0;
        switch (self->x68C) {
        case 0: { CO_000DCC90_000D2760 l(D_008710CC); func_0016E760(self, l); break; }
        case 1: { CO_000DCC90_000D2760 l(D_008710D0); func_0016E760(self, l); break; }
        case 2: { CO_000DCC90_000D2760 l(D_008710D4); func_0016E760(self, l); break; }
        case 3: { CO_000DCC90_000D2760 l(D_008710D8); func_0016E760(self, l); break; }
        case 4:
        case 7: { CO_000DCC90_000D2760 l(D_008710DC); func_0016E760(self, l); break; }
        case 5: { CO_000DCC90_000D2760 l(D_008710E0); func_0016E760(self, l); break; }
        case 6: { CO_000DCC90_000D2760 l(D_008710E8); func_0016E760(self, l); break; }
        }
    }
}
