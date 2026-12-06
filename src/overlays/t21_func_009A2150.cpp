#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_0087436C;
extern "C" u8 D_009A6740[];
extern "C" u8 D_009A6950[];
extern "C" u8 D_007C2DE0[];
extern "C" char* const D_009A5F58[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, s32 f);
extern "C" void func_00539F80(void* o, void* d, void* m);
extern "C" void* func_000E5540(void* h, s32 n);
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001F9E80(void* d, const void* s);
extern "C" void func_001FA0B0(void* d, const void* s);
static inline void* Heap() {
    if (!D_00872CD8) {
        if (!D_0087436C) {
            TMainTask_Construct(D_009A6740);
            func_00539F80(D_009A6740, (void*)TMainTask_Destruct, D_009A6950);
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
struct Q { f32 x, y, z, w; Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct P { Q q; CVector_MORAY v; f32 f20; f32 f24; };
struct P2 { Q q; CVector_MORAY v; s32 w20; s32 w24; f32 f28; P2(const P& s) : q(s.q), v(s.v), w20(0) { f28 = s.f24; } };
extern "C" void NNObject_Construct(void* p);
extern "C" void NNObject_Destruct(void* p, s32 f);
extern "C" void __construct_array(void* p, void* c, void* d, s32 sz, s32 n);
struct Arr3 { u8 b[0x54]; Arr3() { __construct_array(this, (void*)NNObject_Construct, (void*)NNObject_Destruct, 0x1C, 3); } };
struct CO_000DA100_000DA130 { u8 b[0x18]; CO_000DA100_000DA130(); ~CO_000DA100_000DA130(); };
struct CC_CVector_49 { u8 b[0x30]; CC_CVector_49(); };
class B1 { public: u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
class B2 { public: u8 pad[0x28]; virtual void w0(); };
class CC_Gimmick : public B1, public B2 { public: u8 p4C[0x170 - 0x4C]; CC_Gimmick(void* h); };
class BossBarrierDevice : public CC_Gimmick {
public:
    u8 u170; u8 p171[0x180 - 0x171];
    P m180;
    u8 p1A8[0x1B0 - 0x1A8];
    Arr3 m1B0;
    CO_000DA100_000DA130 m204;
    s32 m21C; s32 m220; u8 p224[0x230 - 0x224];
    Q m230;
    CVector_MORAY m240;
    s32 m250; s32 m254; f32 m258; u8 p25C[0x260 - 0x25C];
    CC_CVector_49 m260;
    u8 m290;
    BossBarrierDevice(const P& s);
};
BossBarrierDevice::BossBarrierDevice(const P& s) : CC_Gimmick(func_000E5540(Heap(), 8)), u170(0), m180(s), m21C(0), m220(0), m230(s.q), m240(s.v), m250(0), m258(s.f24) {
    m290 = 0;
    *(char**)this = D_009A5F58[0];
    func_001FA490((char*)this + 0xC0, D_007C2DE0);
    func_001F9E80((char*)this + 0xC0, &m230);
    func_001FA0B0((char*)this + 0xC0, &m240);
}
