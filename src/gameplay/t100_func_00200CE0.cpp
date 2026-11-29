#include "common.h"
static inline long atomic_dec(long* p) { long r = --*p; return r; }
class UnkVirt_00200CE0 {
public:
    long use;
    long weak;
    virtual ~UnkVirt_00200CE0();
    virtual void dispose();
    virtual void destroy();
    void add_ref() { ++use; }
    void weak_release() { if (atomic_dec(&weak) == 0) destroy(); }
    void release() { if (atomic_dec(&use) == 0) { dispose(); weak_release(); } }
};
struct SC {
    UnkVirt_00200CE0* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref(); }
    SC(UnkVirt_00200CE0* p) : pi(p) { if (p != 0) p->add_ref(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP { void* px; SC pn; };
struct P1 { s32 a; void* px; SC pn; };
struct P2 { s32 a; void* px; SC pn; P2(const P1& o) : a(o.a), px(o.px), pn(o.pn.pi) {} };
struct R8 { s32 a, b; };
extern "C" void* D_00872F48;
extern "C" void func_001ECFB0(void* m, void* p);
extern "C" P1 func_00200F40(s32 k, SP s);
extern "C" R8 func_002017D0(void* m, P2 v);
extern "C" s32 func_00200CE0(char* self, SP* sp) {
    func_001ECFB0(D_00872F48, sp->px);
    func_002017D0(self + 4, func_00200F40(*(s32*)(self + 0x14), *sp));
    return (*(s32*)(self + 0x14))++;
}
