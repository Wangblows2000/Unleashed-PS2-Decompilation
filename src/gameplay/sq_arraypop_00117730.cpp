#include "common.h"
class RC { public: virtual void v0(); virtual void v1(); int rc; };
struct H {
    u32 flags; RC* p;
    ~H() { if (flags & 0x8000000) { if (--p->rc == 0) p->v1(); } }
};
extern "C" H* func_0013EAE0(void*, u32, u32);
struct Vec {
    H* vals; u32 size; u32 cap;
    void realloc_(u32 n) { n = (n > 0) ? n : 4; vals = func_0013EAE0(vals, cap * 8, n * 8); cap = n; }
    void shrinktofit() { if (size > 4) realloc_(size); }
    u32 size_() const { return size; }
    u32 capacity() const { return cap; }
    void pop_back() { size--; vals[size].~H(); }
};
struct Arr {
    char pad[0x18]; Vec v;
    s32 Size() { return v.size; }
    void Pop() { v.pop_back(); if (v.size_() <= v.cap >> 2) v.shrinktofit(); }
};
struct HH { u32 flags; Arr* p; };
extern "C" HH* func_00157790(void*, int);
extern "C" HH* func_00157770(void*, int);
extern "C" char* func_00135D70(void*, void*);
extern "C" int func_0014DF20(int);
extern "C" void func_00135B70(void*, void*, ...);
extern "C" int func_00119AD0(void*);
extern "C" void SQVM_Push(void*, H*);
extern "C" s32 sq_throwerror(void*, char*);
extern "C" u8 D_007AAA40[];
extern "C" u8 D_007AAAB0[];
extern "C" char D_007AAAD0[];
extern "C" int sq_arraypop(char* self, int idx, int pushval) {
    if (func_00119AD0(self) < 1) {
        func_00135B70(self, D_007AAAB0);
        return -1;
    }
    HH* r;
    if (idx >= 0) r = func_00157790(self, idx + *(int*)(self + 0x34) - 1);
    else r = func_00157770(self, idx);
    bool ok;
    if (r->flags != 0x8000040) {
        {
            H h; h.p = (RC*)func_00135D70(self, r); h.flags = 0x8000010;
            if (h.flags & 0x8000000) h.p->rc++;
            func_00135B70(self, D_007AAA40, func_0014DF20(0x8000040), (char*)h.p + 0x1C);
        }
        ok = 0;
    } else ok = 1;
    if (!ok) return -1;
    if (r->p->Size() > 0) {
        if (pushval) SQVM_Push(self, &r->p->v.vals[r->p->v.size - 1]);
        r->p->Pop();
        return 0;
    }
    return sq_throwerror(self, D_007AAAD0);
}
/* sq_arraypop was func_00117730 (address 0x00117730); evidence: analysis/naming/names.csv */
