#include "common.h"
class RC36 { public: virtual void v0(); virtual void v1(); s32 rc; };
struct Hd36 {
    u32 flags; RC36* p;
    ~Hd36() { if (flags & 0x08000000) { if (--p->rc == 0) p->v1(); } }
};
extern "C" void func_000D6BF0(void*);
class CD_00121370 {
public:
    Hd36 a;
    Hd36 b;
    ~CD_00121370();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CD_00121370::~CD_00121370() {}
