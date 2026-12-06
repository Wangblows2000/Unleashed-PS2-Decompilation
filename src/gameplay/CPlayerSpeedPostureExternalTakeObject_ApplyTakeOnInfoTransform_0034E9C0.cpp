#include "common.h"
class UnkVirt_0034E9C0 {
public:
    long use_count_;
    long weak_count_;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() { if (--weak_count_ == 0) destroy(); }
};
struct SC {
    UnkVirt_0034E9C0* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP { void* px; SC pn; };
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
typedef CVector V;
struct M { f32 m[16]; };
struct Q { f32 v[4]; };
extern "C" char D_007C2DE0[];
extern "C" char D_007D5970[];
extern "C" char* func_00175BB0(void* s);
extern "C" void* func_00188BD0(char* p);
extern "C" void func_001FA490(M* d, const void* s);
extern "C" SP Message_MsgGetExternalTakeOnInfo_MakeSharedPtr(const M& m);
extern "C" u8 InvokeTargetByIdWithFileLine(char* p, char* s, int n, void* h, const SP& sp);
extern "C" void func_001F9D70(M* m, void* q);
extern "C" void Matrix4_Multiply_InPlace(M* d, M* s);
extern "C" V func_001F9D00(M* m);
extern "C" void func_001F8B90(Q* q, M* m);
extern "C" V func_0016DE60(char* p);
extern "C" void func_0016DE50(char* p, const V& v);
extern "C" V func_001F9CF0(M* m);
extern "C" void func_00188860(char* p, const V& v);
extern "C" V func_001F9C80(M* m);
extern "C" void func_001859B0(char* p, const V& v);
extern "C" void func_0016DF00(char* p, Q* q);
extern "C" void CPlayerSpeedPostureExternalTakeObject_ApplyTakeOnInfoTransform(char* self) {
    char* pl = func_00175BB0(self);
    void* h = func_00188BD0(pl);
    M m;
    func_001FA490(&m, D_007C2DE0);
    {
        SP r = Message_MsgGetExternalTakeOnInfo_MakeSharedPtr(m);
        SP c = r;
        InvokeTargetByIdWithFileLine(*(char**)(pl + 0xD0) + 0x20, D_007D5970, 0xB4, h, c);
    }
    M m2;
    func_001FA490(&m2, D_007C2DE0);
    func_001F9D70(&m2, self + 0x70);
    Matrix4_Multiply_InPlace(&m, &m2);
    V p = func_001F9D00(&m);
    Q q;
    func_001F8B90(&q, &m);
    switch (*(s32*)(self + 0x80)) {
    case 0:
        func_00188860(pl, func_001F9CF0(&m));
        func_001859B0(pl, func_001F9C80(&m));
        func_0016DE50(pl, p);
        func_0016DF00(pl, &q);
        break;
    case 1:
        func_0016DE50(pl, p);
        break;
    case 2:
        func_0016DE50(pl, V(p.x, func_0016DE60(pl).y, p.z));
        break;
    case 3: {
        V t = func_0016DE60(pl);
        func_0016DE50(pl, V(t.x, p.y, t.z));
        break;
    }
    }
}
/* CPlayerSpeedPostureExternalTakeObject_ApplyTakeOnInfoTransform was func_0034E9C0 (address 0x0034E9C0); evidence: analysis/naming/names.csv */
