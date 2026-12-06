#include "common.h"
struct HH { u32 flags; char* p; };
extern "C" HH* func_00157790(void*, int);
extern "C" HH* func_00157770(void*, int);
extern "C" char* func_00135D70(void*, void*);
extern "C" int func_0014DF20(int);
extern "C" void func_00135B70(void*, void*, int, void*);
extern "C" u8 D_007AAA40[];
class RC { public: virtual void v0(); virtual void v1(); int rc; };
struct H {
    u32 flags; RC* p;
    ~H() { if (flags & 0x8000000) { if (--p->rc == 0) p->v1(); } }
};
extern "C" int sq_getstring(char* self, int idx, int* out) {
    HH* r;
    if (idx >= 0) r = func_00157790(self, idx + *(int*)(self + 0x34) - 1);
    else r = func_00157770(self, idx);
    bool ok;
    if (r->flags != 0x8000010) {
        {
            H h; h.p = (RC*)func_00135D70(self, r); h.flags = 0x8000010;
            if (h.flags & 0x8000000) h.p->rc++;
            func_00135B70(self, D_007AAA40, func_0014DF20(0x8000010), (char*)h.p + 0x1C);
        }
        ok = 0;
    } else ok = 1;
    if (!ok) return -1;
    *out = (int)r->p + 0x1C;
    return 0;
}
/* sq_getstring was func_001192E0 (address 0x001192E0); evidence: analysis/naming/names.csv */
