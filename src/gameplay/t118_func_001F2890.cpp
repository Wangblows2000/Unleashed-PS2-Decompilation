#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct V4 { f32 x, y, z, w; };
struct World { char pad[0x54]; char* p54; };
extern "C" {
V4 func_001F1180(const CVector* v);
CVector func_001F11E0(const V4* v);
CVector func_000DB420(CVector& a, const CVector& b);
s32 func_001F12D0(void* p);
void func_005F38B0(World* w);
void func_005F38C0(World* w);
void func_0054A410(void* p);
void func_0054A4D0(void* p);
}
struct Lock {
    World* w;
    Lock(World* x) : w(x) { if (w) func_005F38B0(w); }
    ~Lock() { if (w) func_005F38C0(w); }
};
struct ReadLock {
    World* w;
    ReadLock(World* x) : w(x) {
        if (x) {
            func_0054A410((char*)x + 0x98);
            func_0054A410(x->p54 + 8);
        }
    }
    ~ReadLock() {
        World* x = w;
        if (x) {
            func_0054A4D0(x->p54 + 8);
            func_0054A4D0((char*)x + 0x98);
        }
    }
};
struct RayIn {
    V4 from;
    V4 to;
    u8 enable;
    s32 filter;
    RayIn() : enable(0), filter(0) {}
};
struct RayOut {
    V4 normal;
    f32 frac;
    s32 extra;
    char p18[8];
    s32 key;
    char p24[0x1C];
    s32 idx;
    char p44[0xC];
    void* root;
    RayOut() : frac(1.0f), extra(-1) { key = -1; root = 0; idx = 0; }
};
class hkpRayHitCollector { public: hkpRayHitCollector() {} virtual ~hkpRayHitCollector() {} };
class hkpClosestRayHitCollector : public hkpRayHitCollector {
public:
    f32 early;
    char p8[8];
    RayOut out;
    char tail[8];
    hkpClosestRayHitCollector() { early = 1.0f; }
    virtual ~hkpClosestRayHitCollector() {}
    s32 hasHit() const { return out.root != 0; }
};
extern "C" void* func_005F37A0(World* w, RayIn* in, hkpClosestRayHitCollector* cb);
struct Res { CVector v0; CVector v10; s32 f20; f32 f24; };
extern "C" s32 func_001F2890(World** w, Res* res, const CVector* from, const CVector* to, s32 filter) {
    hkpClosestRayHitCollector cb;
    RayIn in;
    in.from = func_001F1180(from);
    in.to = func_001F1180(to);
    in.filter = filter;
    in.enable = 1;
    {
        Lock l(*w);
        ReadLock r(*w);
        func_005F37A0(*w, &in, &cb);
    }
    void* root = cb.out.root;
    s32 hit = root != 0;
    if (hit) {
        f32 t = cb.out.frac;
        V4 p;
        p.x = (1.0f - t) * in.from.x + t * in.to.x;
        p.y = (1.0f - t) * in.from.y + t * in.to.y;
        p.z = (1.0f - t) * in.from.z + t * in.to.z;
        p.w = (1.0f - t) * in.from.w + t * in.to.w;
        res->f20 = func_001F12D0(root);
        func_000DB420(res->v0, func_001F11E0(&cb.out.normal));
        func_000DB420(res->v10, func_001F11E0(&p));
        res->f24 = cb.out.frac;
        return 1;
    }
    return 0;
}
