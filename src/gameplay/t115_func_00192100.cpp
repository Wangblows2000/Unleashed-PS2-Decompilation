#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
    bool operator!=(const CVector& o) const { return x != o.x || y != o.y || z != o.z; }
};
extern "C" CVector D_007C2DD0;
class G { public: char pad[0x37C]; void* m37C; char pad380[0x450 - 0x380]; CVector m450; };
extern "C" s32 func_001788D0(void* p, int n);
extern "C" CVector func_000DB420(CVector* d, const CVector& s);
extern "C" CVector func_0016E060(G* g);
extern "C" f32 func_001F93A0(const CVector* v);
extern "C" CVector func_001F93C0(const CVector* v);
extern "C" f32 func_001F9300(const CVector& a, const CVector& b);
extern "C" f32 func_0067AFC8(f32 a);
extern "C" CVector func_00192100(G* g, CVector* dir) {
    CVector r(D_007C2DD0);
    if (func_001788D0(g->m37C, 0x49)) {
        if (g->m450 != D_007C2DD0) {
            if (func_001788D0(g->m37C, 0xB)) {
                func_000DB420(&r, g->m450);
            } else {
                CVector p = func_0016E060(g);
                if (func_001F93A0(dir) > 0.2f && func_001F93A0(&p) > 0.2f) {
                    f32 ang = func_001F9300(func_001F93C0(dir), func_001F93C0(&g->m450));
                    if (ang <= func_0067AFC8(270.0f)) {
                        func_000DB420(&r, D_007C2DD0);
                    } else {
                        func_000DB420(&r, g->m450);
                    }
                } else {
                    func_000DB420(&r, g->m450);
                }
            }
        }
    }
    return r;
}
