#include "common.h"
struct HH { u32 flags; char* p; };
extern "C" void SQVM_Push(void*, void*);
extern "C" void* func_00122700(void*);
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
static inline void errp(char* self, HH* r) {
    H h; h.p = (RC*)func_00135D70(self, r); h.flags = 0x8000010;
    if (h.flags & 0x8000000) h.p->rc++;
    func_00135B70(self, D_007AAA40, func_0014DF20(0x8004000), (char*)h.p + 0x1C);
}
struct HP { u32 flags; RC* p; };
extern "C" int sq_createinstance(char* self, int idx) {
    HH* r;
    HP t;
    if (idx >= 0) r = func_00157790(self, idx + *(int*)(self + 0x34) - 1);
    else r = func_00157770(self, idx);
    bool ok;
    if (r->flags != 0x8004000) {
        errp(self, r);
        ok = 0;
    } else ok = 1;
    if (!ok) return -1;
    t.p = (RC*)func_00122700(r->p); t.flags = 0xA008000;
    if (t.flags & 0x8000000) t.p->rc++;
    SQVM_Push(self, &t);
    if (t.flags & 0x8000000) { if (--t.p->rc == 0) t.p->v1(); }
    return 0;
}
/* sq_createinstance was func_0011C250 (address 0x0011C250); evidence: analysis/naming/names.csv */
