#include "common.h"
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
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Q { f32 x, y, z, w; };
struct M40 { char b[0x40]; };
extern "C" {
extern void* D_00872CD8; extern s8 D_00872C48; extern u8 D_00877120[]; extern u8 D_00881280[];
extern u8 D_00851C20[]; extern u8 D_00851C50[]; extern u8 D_0084A2C0[];
extern C_0084A2C0 D_007C2DD0;
extern Q D_007C2DC0;
extern M40 D_007C2DE0;
void TMainTask_Construct(void* p); void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_000E5540(void* m, s32 a);
void SetObjectCharacter_Construct(void* self, void* a);
void NNMotionObject_Construct(void* p);
void NNTexList_Construct(void* p);
void func_001F94C0(void* p);
C_0084A2C0 func_000DB420(C_0084A2C0* a, const C_0084A2C0& b);
void func_001FA490(M40* d, const void* s);
}
inline void VCtor(C_0084A2C0* p) { *(void**)((char*)p + 0xC) = D_0084A2C0; func_001F94C0(p); }
inline void* Mgr3() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00881280);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
struct Self {
    char p0[0x1C]; void* m1C; char p1[0x48 - 0x20]; void* m48; char p2[0xBC - 0x4C];
    s32 mBC; s32 mC0; s32 mC4; f32 mC8; f32 mCC;
    void* mD0; UnkSpCountedBase* mD4; void* mD8; UnkSpCountedBase* mDC;
    s32 mE0; s32 mE4; s32 mE8; s32 mEC;
    char mF0[0x140]; char m230[0x140]; char m370[0x140]; char m4B0[0x20]; M40 m4D0;
    C_0084A2C0 m510; C_0084A2C0 m520; Q m530; s32 m540; s32 m544; s32 m548;
};
extern "C" Self* Enemy_Construct2(Self* self, s32 a, f32 f) {
    SetObjectCharacter_Construct(self, func_000E5540(Mgr3(), 7));
    self->m1C = D_00851C20;
    self->m48 = D_00851C50;
    self->mBC = 0;
    self->mC0 = 0;
    self->mC4 = a;
    self->mC8 = f;
    self->mCC = 1.0f;
    self->mD0 = 0;
    self->mD4 = 0;
    self->mD8 = 0;
    self->mDC = 0;
    self->mE0 = -1;
    self->mE4 = 0;
    self->mE8 = 0;
    self->mEC = 0;
    NNMotionObject_Construct(self->mF0);
    NNMotionObject_Construct(self->m230);
    NNMotionObject_Construct(self->m370);
    NNTexList_Construct(self->m4B0);
    VCtor(&self->m510);
    VCtor(&self->m520);
    ((UnkSharedPtr*)&self->mD0)->reset();
    ((UnkSharedPtr*)&self->mD8)->reset();
    self->m510.x = 1.0f;
    self->m510.y = 1.0f;
    self->m510.z = 1.0f;
    func_000DB420(&self->m520, D_007C2DD0);
    self->m530 = D_007C2DC0;
    func_001FA490(&self->m4D0, &D_007C2DE0);
    self->m540 = 0;
    self->m544 = 0;
    self->m548 = 0;
    return self;
}
/* Enemy_Construct2 was func_00277820 (address 0x00277820); evidence: analysis/naming/names.csv */
