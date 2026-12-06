#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_0087436C;
extern "C" u8 D_009A6740[];
extern "C" u8 D_009A6890[];
extern "C" u8 D_007C2DE0[];
extern "C" char* const D_009A4DE0[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, s32 f);
extern "C" void func_00539F80(void* o, void* d, void* m);
extern "C" void* func_000E5540(void* h, s32 n);
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001FA0B0(void* d, const void* s);
static inline void* Heap() {
    if (!D_00872CD8) {
        if (!D_0087436C) {
            TMainTask_Construct(D_009A6740);
            func_00539F80(D_009A6740, (void*)TMainTask_Destruct, D_009A6890);
            D_0087436C = 1;
        }
        D_00872CD8 = D_009A6740;
    }
    return D_00872CD8;
}
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
struct CC_NNModel { u8 b[0x20]; CC_NNModel(); };
struct CO_000DA100_000DA130 { u8 b[0x18]; CO_000DA100_000DA130(); ~CO_000DA100_000DA130(); };
struct CC_003D8560 { u8 b[0x10]; CC_003D8560(); };
struct CC_CVector_49 { u8 b[0x30]; CC_CVector_49(); };
class B1 { public: u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
class B2 { public: u8 pad[0x28]; virtual void w0(); };
class CC_Gimmick : public B1, public B2 { public: u8 p4C[0x170 - 0x4C]; CC_Gimmick(void* h); };
class BossMorayBarrier : public CC_Gimmick {
public:
    u8 u170; u8 p171[3];
    CC_NNModel m174;
    CO_000DA100_000DA130 m194;
    CC_003D8560 m1AC;
    CC_NNModel m1BC;
    CO_000DA100_000DA130 m1DC;
    CC_003D8560 m1F4;
    u8 p204[0xC];
    CVector_MORAY m210;
    s32 m220; s32 m224; s32 m228; f32 m22C; f32 m230; f32 m234; s32 m238; s32 m23C; s32 m240; f32 m244; u8 p248[8];
    CC_CVector_49 m250;
    u8 p280[4];
    s32 m284; s32 m288; s32 m28C; s32 m290; s32 m294;
    BossMorayBarrier(const CVector_MORAY& s);
};
BossMorayBarrier::BossMorayBarrier(const CVector_MORAY& s) : CC_Gimmick(func_000E5540(Heap(), 8)), u170(0), m210(s),
    m220(0), m224(0), m228(m224), m22C(0.2f), m230(0.6f), m234(1.0f), m238(0), m23C(0), m240(0), m244(1.0f),
    m284(0), m288(0), m28C(0), m290(-1), m294(-1) {
    *(char**)this = D_009A4DE0[0];
    func_001FA490((char*)this + 0xC0, D_007C2DE0);
    func_001FA0B0((char*)this + 0xC0, &m210);
}
