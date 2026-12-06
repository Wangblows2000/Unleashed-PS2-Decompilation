#include "common.h"
class CVector_ENM_DAY;
extern "C" void func_00517E30(CVector_ENM_DAY* v, const void* p);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const void* p) { func_00517E30(this, p); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q931040 { f32 v[4]; Q931040() {} Q931040(const Q931040& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; v[3] = o.v[3]; } };
struct M931040 { f32 m[16]; };
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct Prm931040 { s32 w[0x20]; };
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount() : pi_(0) {}
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    void swap(UnkSharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { UnkSharedPtr().swap(*this); }
};
extern "C" u8 D_00865F20[];
extern "C" u8 D_00865F50[];
extern "C" u8 D_00865FD0[];
extern "C" u8 D_008621F8[];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DE0[];
extern "C" {
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_00948C10[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_00109F00(void* m, s32 a, BB* b);
void EnemyOpt_Construct(void* p, s32 a, s32 b, f32 c, f32 d);
void CStateMachineBase_Construct(void* p);
void func_001F9760(void* d, const void* s);
void DisplayerBase_Construct2(void* p);
void CLCube_ConstructByKind(void* p, s32 a, s32 b);
void func_001FA0B0(void* m, const CVector_ENM_DAY& v);
Q931040 func_00516E40(const void* p);
void func_001F9E80(void* m, const Q931040& q);
void func_00278B40(void* p, const CVector_ENM_DAY& v);
void func_00278BB0(void* p, const Q931040& q);
M931040 func_001F8A30(const void* p);
CVector_ENM_DAY func_001F9C80(const M931040& m);
CVector_ENM_DAY func_008CF260(void* v, const CVector_ENM_DAY& r);
s32 func_00279020(void* p, void* v);
void func_001F80F0(void* p, void* q);
void func_0067ECC8(void* p, s32 c, u32 n);
CVector_ENM_DAY func_008E2590(void* a, void* b);
void func_001FA490(M931040* d, const void* s);
void func_001F9F50(M931040* m, s32 a);
void func_001F94D0(void* v, f32 f);
void func_001F92E0(void* v, const CVector_ENM_DAY& r);
void func_00932D10(void* p);
}
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_00948C10);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
extern "C" u8* EnmEggFighterMissile_Construct_ENM_DAY(u8* p, Prm931040* a) {
    EnemyOpt_Construct(p, 1, 0, ((volatile f32*)a)[12], 0.0f);
    *(void**)(p + 0x1C) = D_00865F20;
    *(void**)(p + 0x48) = D_00865F50;
    p[0x990] = 0;
    *(Prm931040*)(p + 0x994) = *a;
    u8* m = p + 0xA14;
    CStateMachineBase_Construct(m);
    *(void**)m = D_00865FD0;
    *(s32*)(p + 0xA6C) = 0;
    *(s32*)(p + 0xA70) = 0;
    *(s32*)(p + 0xA74) = 0;
    *(s32*)(p + 0xA78) = 0;
    *(s32*)(p + 0xA7C) = 1;
    *(s32*)(p + 0xA80) = 0;
    *(s32*)(p + 0xA84) = 1;
    *(s32*)(p + 0xA88) = 0;
    *(s32*)(p + 0xA8C) = 1;
    *(s32*)(p + 0xA90) = 1;
    *(s32*)(p + 0xA94) = 0;
    *(s32*)(p + 0xA98) = 0;
    *(void**)(p + 0xAAC) = D_008621F8;
    func_001F9760(p + 0xAA0, D_007C2DD0);
    *(void**)(p + 0xABC) = D_008621F8;
    func_001F9760(p + 0xAB0, D_007C2DD0);
    *(void**)(p + 0xACC) = D_008621F8;
    func_001F9760(p + 0xAC0, D_007C2DD0);
    *(s32*)(p + 0xAE0) = 0;
    *(s32*)(p + 0xAE4) = 0;
    DisplayerBase_Construct2(p + 0xAE8);
    CLCube_ConstructByKind(p + 0xB14, 0, 1);
    BB* bb = (BB*)(SS*)p;
    func_00109F00(GetMgr(), 1, bb);
    CVector_ENM_DAY t1(p + 0x99C);
    Q931040 t2 = func_00516E40(p + 0x9A8);
    func_001FA0B0(p + 0x4D0, t1);
    func_001F9E80(p + 0x4D0, t2);
    func_00278B40(p, t1);
    func_00278BB0(p, t2);
    func_008CF260(p + 0xAC0, func_001F9C80(func_001F8A30(p + 0x530)));
    *(s32*)(p + 0x548) = func_00279020(p, p + 0xAC0);
    func_001F80F0(p, p + 0x520);
    func_0067ECC8(p + 0xAD0, 0, 8);
    func_0067ECC8(p + 0xAD8, 0, 8);
    ((UnkSharedPtr*)(p + 0xAE0))->reset();
    func_008E2590(p + 0xAB0, p + 0x99C);
    if (*(s32*)(p + 0x9D4) == 1) {
        M931040 mt;
        func_001FA490(&mt, D_007C2DE0);
        func_001F9F50(&mt, (s32)(182.044449f * *(f32*)(p + 0x9F8)));
        func_008CF260(p + 0xAB0, func_001F9C80(mt));
        func_001F94D0(p + 0xAB0, *(f32*)(p + 0x9FC));
        func_001F92E0(p + 0xAB0, CVector_ENM_DAY(p + 0x99C));
    }
    func_00932D10(p);
    *(f32*)(p + 0xB24) = 16.0f;
    *(f32*)(p + 0xB28) = 56.0f;
    *(f32*)(p + 0xB2C) = 11.0f;
    *(f32*)(p + 0xB30) = 23.0f;
    return p;
}
