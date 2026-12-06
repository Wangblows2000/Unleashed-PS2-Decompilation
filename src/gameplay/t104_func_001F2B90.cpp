#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
typedef CVector V;
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Out { s32 hit; };
struct World { char pad[0x54]; char* sub; char pad58[0x98 - 0x58]; char m98[4]; };
class hkpRayHitCollector {
public:
    hkpRayHitCollector() { frac = 1.0f; }
    virtual void v0();
    virtual ~hkpRayHitCollector() {}
    f32 frac;
};
class CPhysicsWorld_CRayHitCollector : public hkpRayHitCollector {
public:
    CPhysicsWorld_CRayHitCollector(Out* o) : out(o) {}
    virtual void v0();
    virtual ~CPhysicsWorld_CRayHitCollector() {}
    Out* out;
};
struct In {
    V4 from;
    V4 to;
    u8 enable;
    u32 filter;
    In() { enable = 0; filter = 0; }
};
extern "C" char D_00880300[];
extern "C" char D_00880320[];
extern "C" void func_001F1AA0(Out* o);
extern "C" V4 func_001F1180(const V& v);
extern "C" V func_000DB420(void* d, const V& v);
extern "C" void func_005F38B0(World* w);
extern "C" void func_005F38C0(World* w);
extern "C" void func_0054A410(void* p);
extern "C" void func_0054A4D0(void* p);
extern "C" void func_005F37A0(World* w, In* in, CPhysicsWorld_CRayHitCollector* c);
struct L1 {
    World* w;
    L1(World* x) : w(x) { if (w) func_005F38B0(w); }
    ~L1() { if (w) func_005F38C0(w); }
};
struct L2 {
    World* w;
    L2(World* x) : w(x) { if (x) { func_0054A410(x->m98); func_0054A410(x->sub + 8); } }
    ~L2() { World* t = w; if (t) { func_0054A4D0(t->sub + 8); func_0054A4D0(t->m98); } }
};
static inline void cast(World** w, In* in, CPhysicsWorld_CRayHitCollector* c) {
    L1 l1(*w);
    L2 l2(*w);
    func_005F37A0(*w, in, c);
}
extern "C" s32 func_001F2B90(World** w, Out* out, const V& from, const V& to, u32 filter) {
    func_001F1AA0(out);
    CPhysicsWorld_CRayHitCollector col(out);
    In in;
    in.from = func_001F1180(from);
    in.to = func_001F1180(to);
    in.filter = filter;
    func_000DB420(D_00880300, from);
    func_000DB420(D_00880320, to);
    cast(w, &in, &col);
    if (out->hit) return 1;
    return 0;
}
