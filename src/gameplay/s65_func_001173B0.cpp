#include "common.h"
extern "C" void* func_0013EAD0(u32);
extern "C" void SQClass_Construct(void*, void*, void*);
extern "C" void func_00157540(void*);
extern "C" struct HH* func_00157770(void*, int);
extern "C" void SQVM_Push(void*, void*);
extern "C" int sq_throwerror(void*, void*);
extern "C" u8 D_007AAA90[];
class RC { public: virtual void v0(); virtual void v1(); int rc; };
struct H {
    u32 flags; RC* p;
    ~H() { if (flags & 0x8000000) { if (--p->rc == 0) p->v1(); } }
};
struct HH { u32 flags; void* p; };
extern "C" int func_001173B0(char* self, int n) {
    void* s3 = 0;
    if (n) {
        HH* r = func_00157770(self, -1);
        if (r->flags != 0x8004000) return sq_throwerror(self, D_007AAA90);
        s3 = r->p;
    }
    char* s2 = *(char**)(self + 0x80);
    void* o = func_0013EAD0(0x5C);
    if (o) SQClass_Construct(o, s2, s3);
    if (s3) func_00157540(self);
    {
        H h; h.flags = 0x8004000; h.p = (RC*)o;
        if (h.flags & 0x8000000) h.p->rc++;
        SQVM_Push(self, &h);
    }
    return 0;
}
