#include "common.h"
extern "C" void func_0051F120(void*);
extern "C" void func_001084F0(void*);
extern "C" void func_000D6BF0(void*);
struct X { int a; void* b; };
struct CD_000D2760 { char pad[0xC]; X* x; char pad2[8]; ~CD_000D2760(); };
struct NeParticle_Texture {
    CD_000D2760 m;
    virtual ~NeParticle_Texture();
    void operator delete(void* p) { func_000D6BF0(p); }
};
NeParticle_Texture::~NeParticle_Texture() {
    if (m.x) {
        func_0051F120(m.x->b);
        func_001084F0(m.x);
    }
}
