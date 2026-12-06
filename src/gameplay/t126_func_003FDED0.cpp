#include "common.h"
class UnkVirt_003FDED0 {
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
    UnkVirt_003FDED0* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP { void* px; SC pn; };
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
typedef CVector V;
extern "C" void* D_00872F48;
extern "C" char D_007F5F00[];
extern "C" void* func_001ED750(void* p, int a, int b);
extern "C" V func_001F9D00(void* p);
extern "C" V func_001F9CF0(void* p);
extern "C" V func_001F93C0(const V& v);
extern "C" V func_0016F6D0(const V& v, f32 s);
extern "C" SP func_003FE820(const V& a, const V& b, const f32& c, const f32& d, const bool& e, const bool& f, const bool& g);
extern "C" SP Message_MsgActionChain_MakeSharedPtr(void* a, void* b, const int& c);
extern "C" void func_0010BD30(f32 f, char* p, char* s, int n, void* h, const SP& sp);
extern "C" u8 InvokeTargetByIdWithFileLine(char* p, char* s, int n, void* h, const SP& sp);
extern "C" void GimSonicSpring_SendSpringImpulse(char* self) {
    void* h = func_001ED750(D_00872F48, 0, 0);
    V a = func_001F9D00(self + 0xC0);
    V d = func_0016F6D0(func_001F93C0(func_001F9CF0(self + 0xC0)), *(f32*)(self + 0x1A4));
    {
        f32 w = *(f32*)(self + 0x1A8);
        f32 q = *(f32*)(self + 0x1AC) / *(f32*)(self + 0x1A4);
        bool b1 = *(s32*)(self + 0x1B0) != 0;
        bool b2 = *(s32*)(self + 0x1B4) != 0;
        bool b3 = *(s32*)(self + 0x1B8) != 0;
        SP r = func_003FE820(a, d, w, q, b1, b2, b3);
        SP c = r;
        func_0010BD30(0.0f, self + 0x20, D_007F5F00, 0x159, h, c);
    }
    {
        int k = 2;
        SP r = Message_MsgActionChain_MakeSharedPtr(self + 0x198, self + 0x19C, k);
        SP c = r;
        InvokeTargetByIdWithFileLine(self + 0x20, D_007F5F00, 0x15F, h, c);
    }
}
/* GimSonicSpring_SendSpringImpulse was func_003FDED0 (address 0x003FDED0); evidence: analysis/naming/names.csv */
