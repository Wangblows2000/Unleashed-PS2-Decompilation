#include "common.h"
class Obj { public: virtual void v0(); virtual void v1(); int ref; };
struct Val {
    u32 type; Obj* p;
    Val(Obj* o) : type(0x08000010), p(o) { if (type & 0x08000000) p->ref++; }
    ~Val() { if (type & 0x08000000) { if (--p->ref == 0) p->v1(); } }
};
struct R { char p0[0x78]; int kind; };
struct RR { char p0[4]; R* r; };
extern "C" char D_007AB210[];
extern "C" char D_007AB220[];
extern "C" char D_007AB228[];
extern "C" RR* func_00157790(void*, void*);
extern "C" Obj* func_0013EB80(void*, char*, int);
extern "C" void func_001576B0(void*, Val*);
extern "C" int func_00120630(char* self) {
    switch (func_00157790(self, *(void**)(self + 0x34))->r->kind) {
    case 1: {
        Val v(func_0013EB80(*(void**)(self + 0x80), D_007AB210, -1));
        func_001576B0(self, &v);
        break;
    }
    case 0: {
        Val v(func_0013EB80(*(void**)(self + 0x80), D_007AB220, -1));
        func_001576B0(self, &v);
        break;
    }
    case 2: {
        Val v(func_0013EB80(*(void**)(self + 0x80), D_007AB228, -1));
        func_001576B0(self, &v);
        break;
    }
    }
    return 1;
}
