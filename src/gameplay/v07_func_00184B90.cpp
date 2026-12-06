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
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    f32* px;
    UnkSharedCount pn;
};
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {} };
typedef CVector CV;
struct Hit { CV p; CV n; void* o; };
class CC_001FE690 { public: char b[0x10]; CC_001FE690(); };
class CC_001FE960 { public: char b[0x10]; CC_001FE960(int); };
extern "C" void* func_001FEE70(const CC_001FE690&, const CC_001FE960&);
extern "C" void func_00202210(void*, void*);
extern "C" int func_00167510(void*, void**, f32*, int);
extern "C" f32 func_00167660(void*);
extern "C" f32 D_00872E4C;
extern "C" CV func_000ED300(const CV&, const CV&);
extern "C" u8 func_002021D0(void*, Hit*, const CV*, const CV*, int);
extern "C" void* func_00201C00(void*);
extern "C" UnkSharedPtr func_00192E40(CV*);
extern "C" s32 func_0010BB70(void*);
extern "C" char D_007B1930[];
extern "C" u8 InvokeTargetByIdWithFileLine(void*, char*, int, s32, UnkSharedPtr);
struct S { char p0[0xD0]; char* xD0; char p1[0x114 - 0xD4]; void* x114; char p2[0x480 - 0x118]; void* x480; };
extern "C" u8 CPlayerSpeedContext_GetGroundPathDistance(S* self, s32* out1, f32* out2, const CV* pos, f32 r)
{
    void* p;
    f32 f;
    *out1 = 0;
    void* w = self->x480;
    func_00202210(w, func_001FEE70(CC_001FE690(), CC_001FE960(0x15)));
    f32 h;
    if (func_00167510(self->x114, &p, &f, 0x11)) h = f * func_00167660(p);
    else h = D_00872E4C;
    CV top = func_000ED300(*pos, CV(0.0f, 0.75f * -h, 0.0f));
    Hit hit;
    u8 ok = func_002021D0(self->x480, &hit, &top, &func_000ED300(top, CV(0.0f, -r, 0.0f)), 1);
    if (ok) {
        void* o = func_00201C00(hit.o);
        if (o) {
            UnkSharedPtr sp = func_00192E40(&hit.n);
            if (InvokeTargetByIdWithFileLine(self->xD0 + 0x20, D_007B1930, 0x880, func_0010BB70(o), sp)) {
                *out2 = sp.px[9];
                *out1 = func_0010BB70(o);
                return 1;
            }
        }
    }
    return 0;
}
/* CPlayerSpeedContext_GetGroundPathDistance was func_00184B90 (address 0x00184B90); evidence: analysis/naming/names.csv */
