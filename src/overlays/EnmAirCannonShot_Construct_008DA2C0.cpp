#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY();
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F94C0(CVector_ENM_DAY* p);
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY() { func_001F94C0(this); }
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
struct M4 {
    u8 b[0x40];
    M4(const M4& o);
} __attribute__((aligned(16)));
extern "C" void func_001FA490(M4* d, const M4* s);
inline M4::M4(const M4& o) { func_001FA490(this, &o); }
struct Q4 {
    f32 x, y, z, w;
    Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
struct Q48 {
    Q4 q;
    CVector_ENM_DAY a;
    M4 m;
    CVector_ENM_DAY b;
    CVector_ENM_DAY c;
    f32 f80, f84, f88;
    s32 i8c, i90, i94;
};
struct CO_000D2930_000D2850 { char b[0x2C]; CO_000D2930_000D2850(); ~CO_000D2930_000D2850(); };
class UnkM_008DA2C0 { public: virtual void a0(); virtual void a1(); virtual void a2(s32 a); };
extern "C" u8 D_00948130[];
extern "C" u8 D_00948490[];
extern "C" void* D_00872D88;
extern "C" s8 D_00873F8C;
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* c);
extern "C" void func_00109F00(void* p, s32 a, char* b);
extern "C" char* func_001F7C90(s32 a, s32 b);
extern "C" char* func_000FDA10(char* p, s32 a);
extern "C" void func_000DA520(char* a, char* b, char* c);
extern "C" CVector_ENM_DAY func_008CF260(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void func_001FA0B0(char* p, const CVector_ENM_DAY* v);
extern "C" void func_001F9E80(char* p, const Q4* q);
class UnkX_008DA2C0 {
public:
    char pad[0x1C];
    virtual ~UnkX_008DA2C0();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
class UnkB2_008DA2C0 { public: char pad[0x28]; virtual void w0(); };
class CO_003783C0_00378480 : public UnkX_008DA2C0, public UnkB2_008DA2C0 {
public:
    CO_003783C0_00378480();
    virtual ~CO_003783C0_00378480();
};
class EnmAirCannonShot : public CO_003783C0_00378480 {
public:
    char p0[0xE70 - 0x4C];
    u8 ue70;
    char p1[0xE80 - 0xE71];
    Q48 me80;
    CO_000D2930_000D2850 mf20;
    s32 uf4c;
    CVector_ENM_DAY mf50;
    CVector_ENM_DAY mf60;
    EnmAirCannonShot(const Q48& src);
    virtual ~EnmAirCannonShot();
};
EnmAirCannonShot::EnmAirCannonShot(const Q48& src) : ue70(0), me80(src), uf4c(0) {
    char* s = (char*)this;
    CVector_ENM_DAY v(me80.a);
    f32 qw, qz, qy, qx;
    qx = me80.q.x;
    qy = me80.q.y;
    qz = me80.q.z;
    qw = me80.q.w;
    UnkB2_008DA2C0* b = this;
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, CMessageManager_Destruct, D_00948490);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    func_00109F00(D_00872D88, 1, (char*)b);
    func_008CF260(*(CVector_ENM_DAY*)(s + 0x520), v);
    ((Q4*)(s + 0x530))->x = qx;
    ((Q4*)(s + 0x530))->y = qy;
    ((Q4*)(s + 0x530))->z = qz;
    ((Q4*)(s + 0x530))->w = qw;
    func_001FA0B0(s + 0x4D0, &v);
    func_001F9E80(s + 0x4D0, (Q4*)(s + 0x530));
    func_008CF260(*(CVector_ENM_DAY*)(s + 0x5A0), me80.b);
    char* r = func_001F7C90(1, 7);
    ((UnkM_008DA2C0*)(s + 0x370))->a2(*(s32*)(func_000FDA10(func_000FDA10(r, 0), 0) + 0x14));
    func_000DA520(s + 0x4B0, s + 0x370, func_000FDA10(r, 1));
}
