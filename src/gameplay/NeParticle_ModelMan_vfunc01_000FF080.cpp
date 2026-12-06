#include "common.h"
extern "C" void* func_000D6BD0(int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class NeParticle_Model {
public:
    int a[3];
    int b, c, d, e, f, g;
    NeParticle_Model() {
        for (unsigned i = 0; i < 3; i++) a[i] = 0;
        b = 0; c = 0; d = 0; e = 0; f = 0; g = 0;
    }
    virtual void v0() {}
};
extern "C" NeParticle_Model* NeParticle_ModelMan_vfunc01() { return new NeParticle_Model(); }
/* NeParticle_ModelMan_vfunc01 was func_000FF080 (address 0x000FF080); evidence: analysis/naming/names.csv */
