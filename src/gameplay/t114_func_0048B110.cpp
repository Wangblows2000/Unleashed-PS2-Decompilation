#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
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
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
class CVector;
extern "C" void func_001F9760(CVector* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const void* s) { func_001F9760(this, s); }
    virtual ~CVector() {}
};
struct U { u32 v; };
struct Bits;
extern "C" void func_00193BA0(Bits*);
extern "C" void func_00193B70(Bits*);
extern "C" void func_00192810(Bits*, u32, s32);
struct Z { Z() {} };
struct Bits {
    u8 b[16];
    Bits() { func_00193BA0(this); }
    Bits(U a0, Z);
} __attribute__((aligned(16)));
inline const UnkSharedPtr& cr(const UnkSharedPtr& x) { return x; }
extern "C" {
extern U D_008731DC;
extern void* D_008731BC;
extern char* D_0077F760[];
extern char D_007B1F90[];
extern char D_007FEEC0[];
void func_0067D008(void*, char*);
void func_0067B560();
struct T16 { f32 m[16]; };
T16 func_001FA500(const void*, const void*);
CVector func_001F9D00(const T16&);
s32 func_002A61B0(void*, Bits*);
UnkSharedPtr func_002DA830(s32*, CVector*, CVector*);
void InvokeTargetByIdWithFileLine(void* p, char* n, s32 k, s32 id, UnkSharedPtr sp);
}
inline Bits build(U a0) {
    U a[1];
    a[0] = a0;
    Bits r;
    func_00193B70(&r);
    for (u32 i = 0; i < 1; i++) {
        if (a[i].v >= 0x80) {
            func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007B1F90);
            func_0067B560();
        }
        func_00192810(&r, a[i].v, 1);
    }
    return r;
}
inline Bits::Bits(U a0, Z) {
    func_00193BA0(this);
    *this = build(a0);
}
inline s32 mk() {
    Bits b1(D_008731DC, Z());
    return func_002A61B0(D_008731BC, &b1);
}
extern "C" s32 CSonicBossLaser_HandleHitEventCollision(char* self, s32* id) {
    if (*(u16*)(self + 4) & 1) return 0;
    CVector v(&func_001F9D00(func_001FA500(self + 0x360, self + 0x3A0)));
    CVector z(0.0f, 0.0f, 0.0f);
    s32 u = mk();
    InvokeTargetByIdWithFileLine(self + 0x20, D_007FEEC0, 0x1C5, *id, cr(func_002DA830(&u, &v, &z)));
    return 1;
}
/* CSonicBossLaser_HandleHitEventCollision was func_0048B110 (address 0x0048B110); evidence: analysis/naming/names.csv */
