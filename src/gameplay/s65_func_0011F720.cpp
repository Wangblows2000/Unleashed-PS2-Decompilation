#include "common.h"
struct HH { f32 a; char* b; };
extern "C" HH* func_00157790(void*, int);
extern "C" char* func_00149EE0(void*, int);
extern "C" int func_00683658(int);
extern "C" void* func_0013EB80(void*, void*, int);
extern "C" void func_001576B0(void*, void*);
class RC { public: virtual void v0(); virtual void v1(); int rc; };
struct H {
    u32 flags; RC* p;
    ~H() { if (flags & 0x8000000) { if (--p->rc == 0) p->v1(); } }
};
extern "C" int func_0011F720(char* self) {
    HH l = *func_00157790(self, *(int*)(self + 0x34));
    int n = *(int*)(l.b + 0x14);
    char* src = l.b + 0x1C;
    char* buf = func_00149EE0(*(void**)(self + 0x80), n);
    for (int i = 0; i < n; i++) buf[i] = func_00683658(src[i]);
    {
        H h; h.p = (RC*)func_0013EB80(*(void**)(self + 0x80), buf, n); h.flags = 0x8000010;
        if (h.flags & 0x8000000) h.p->rc++;
        func_001576B0(self, &h);
    }
    return 1;
}
