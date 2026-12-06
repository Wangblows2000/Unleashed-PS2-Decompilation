#include "common.h"
class CVector_ENM_DAY;
extern "C" void func_00517E30(CVector_ENM_DAY* v, const void* p);
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const void* p) { func_00517E30(this, p); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    void* operator new(unsigned int, void* q) throw() { return q; }
    virtual ~CVector_ENM_DAY() {}
};
struct Q8F0540 { f32 v[4]; Q8F0540() {} Q8F0540(const Q8F0540& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; v[3] = o.v[3]; } };
struct M8F0540 { f32 m[16]; };
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct Prm8F0540 { s32 w[0x2A]; };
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
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
struct TV { f32 x, y, z; void* vt; };
struct E1 {};
struct E2 {};
extern "C" u8 D_00863750[];
extern "C" u8 D_00863780[];
extern "C" u8 D_008621F8[];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DE0[];
extern "C" {
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_00948780[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_00109F00(void* m, s32 a, BB* b);
void EnemyOpt_Construct(void* p, s32 a, s32 b, f32 c, f32 d);
void func_0029BB30(void* p);
void func_001F9760(void* d, const void* s);
void func_001FA490(void* d, const void* s);
void func_008F3D50(void* p, const E1& a, const E2& b);
void DisplayerBase_Construct2(void* p);
void CLCube_ConstructByKind(void* p, s32 a, s32 b);
void func_001FA0B0(void* m, const CVector_ENM_DAY& v);
Q8F0540 func_00516E40(const void* p);
void func_001F9E80(void* m, const Q8F0540& q);
void func_00278B20(void* p, void* q);
void func_00278B80(void* p, void* q);
void func_00279180(void* p);
M8F0540 func_001F8A30(const void* p);
CVector_ENM_DAY func_001F9C80(const M8F0540& m);
CVector_ENM_DAY func_008CF260(void* v, const CVector_ENM_DAY& r);
s32 func_00279020(void* p, void* v);
void func_001F80F0(void* p, void* q);
void func_008F3320(void* p);
}
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_00948780);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
extern "C" u8* CVector_Construct3_ENM_DAY(u8* p, Prm8F0540* a, s32 b) {
    E1 e1;
    E2 e2;
    EnemyOpt_Construct(p, 1, 0, ((volatile f32*)a)[12], 0.0f);
    *(void**)(p + 0x1C) = D_00863750;
    *(void**)(p + 0x48) = D_00863780;
    p[0x990] = 0;
    *(Prm8F0540*)(p + 0x994) = *a;
    *(s32*)(p + 0xA3C) = b;
    *(s32*)(p + 0xA40) = 0;
    *(s32*)(p + 0xA44) = 0;
    *(s32*)(p + 0xA48) = 0;
    func_0029BB30(p + 0xA4C);
    *(s32*)(p + 0xA80) = 0;
    *(s32*)(p + 0xA84) = 0;
    *(s32*)(p + 0xA88) = 0;
    *(s32*)(p + 0xA8C) = 0;
    *(s32*)(p + 0xA90) = 1;
    *(s32*)(p + 0xA94) = 0;
    *(s32*)(p + 0xA98) = 0;
    *(s32*)(p + 0xA9C) = 1;
    *(s32*)(p + 0xAA0) = 0;
    *(s32*)(p + 0xAA4) = 1;
    *(s32*)(p + 0xAA8) = 0;
    *(s32*)(p + 0xAAC) = 1;
    *(s32*)(p + 0xAB0) = 0;
    *(s32*)(p + 0xAB4) = 0;
    *(s32*)(p + 0xAB8) = 0;
    *(s32*)(p + 0xABC) = 0;
    *(s32*)(p + 0xAC0) = 0;
    *(s32*)(p + 0xAC4) = 0;
    *(s32*)(p + 0xAC8) = 0;
    *(void**)(p + 0xADC) = D_008621F8;
    func_001F9760(p + 0xAD0, D_007C2DD0);
    *(void**)(p + 0xAEC) = D_008621F8;
    func_001F9760(p + 0xAE0, D_007C2DD0);
    *(void**)(p + 0xAFC) = D_008621F8;
    func_001F9760(p + 0xAF0, D_007C2DD0);
    *(void**)(p + 0xB0C) = D_008621F8;
    func_001F9760(p + 0xB00, D_007C2DD0);
    *(void**)(p + 0xB1C) = D_008621F8;
    func_001F9760(p + 0xB10, D_007C2DD0);
    {
        TV t;
        t.x = 0.0f;
        t.vt = D_008621F8;
        t.y = 1.0f;
        t.z = 0.0f;
        *(void**)(p + 0xB2C) = D_008621F8;
        func_001F9760(p + 0xB20, &t);
        t.vt = D_008621F8;
    }
    *(void**)(p + 0xB3C) = D_008621F8;
    func_001F9760(p + 0xB30, D_007C2DD0);
    func_001FA490(p + 0xB40, D_007C2DE0);
    *(s32*)(p + 0xB80) = 0;
    *(s32*)(p + 0xB84) = 0;
    *(void**)(p + 0xB9C) = D_008621F8;
    func_001F9760(p + 0xB90, D_007C2DD0);
    *(void**)(p + 0xBAC) = D_008621F8;
    func_001F9760(p + 0xBA0, D_007C2DD0);
    *(void**)(p + 0xBBC) = D_008621F8;
    func_001F9760(p + 0xBB0, D_007C2DD0);
    func_008F3D50(p + 0xBC0, e1, e2);
    *(s32*)(p + 0xBD0) = 0;
    *(s32*)(p + 0xBD4) = 0;
    *(s32*)(p + 0xBD8) = 0;
    *(s32*)(p + 0xBDC) = 0;
    CLCube_ConstructByKind(p + 0xBE0, 0, 1);
    *(s32*)(p + 0xBE8) = 0;
    *(s32*)(p + 0xBEC) = 0;
    DisplayerBase_Construct2(p + 0xBF0);
    BB* bb = (BB*)(SS*)p;
    func_00109F00(GetMgr(), 1, bb);
    func_001FA0B0(p + 0x4D0, CVector_ENM_DAY(p + 0x99C));
    func_001F9E80(p + 0x4D0, func_00516E40(p + 0x9A8));
    func_00278B20(p, p + 0x99C);
    func_00278B80(p, p + 0x9A8);
    func_00279180(p);
    func_008CF260(p + 0xB10, func_001F9C80(func_001F8A30(p + 0x530)));
    *(s32*)(p + 0x548) = func_00279020(p, p + 0xB10);
    func_001F80F0(p, p + 0x520);
    ((UnkSharedPtr*)(p + 0xBE8))->reset();
    func_008F3320(p);
    return p;
}
