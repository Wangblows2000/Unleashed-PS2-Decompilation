#include "common.h"
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() {
        if (--use == 0) {
            dispose();
            weak_release();
        }
    }
};
struct SC {
    CB* pi;
    SC() : pi(0) {}
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref_copy(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct E { void* px; SC pn; };
struct Str {
    u32 w[3];
    Str() { u32* q = w; for (u32 i = 0; i < 3; i++) q[i] = 0; }
};
struct T {
    u32 n;
    u32 m4;
    u32 m8;
    E* mC;
    Str m10;
    T() : m4(0), m8(0), mC(0) {}
};
struct Raw { void* a; void* b; };
struct SPT;
extern "C" void SharedPtr_CFontConverseGroup_Construct(Raw*, T*);
extern "C" void func_002FDB20(Raw*, SPT*);
extern "C" void func_002FB7D0(Raw*, s32);
struct SPT {
    T* px;
    SC pn;
    SPT() : px(0) {}
    void reset(T* p) {
        Raw tmp;
        SharedPtr_CFontConverseGroup_Construct(&tmp, p);
        func_002FDB20(&tmp, this);
        func_002FB7D0(&tmp, -1);
    }
};
struct Tag { Tag() {} };
extern "C" u32 func_002FCD20(char**);
extern "C" void BasicString_ReplaceRange(void*, s32, s32, char*, char*, Tag);
extern "C" E func_002FCDD0(char**);
extern "C" void func_002FE500(void*, E*, s32, const E&);
extern "C" SPT CFontConverseGroup_ReadFromStream(char** pp) {
    char* p = *pp;
    SPT sp;
    sp.reset(new T);
    u32 len = func_002FCD20(&p);
    BasicString_ReplaceRange(&sp.px->m10, 0, 0, p, p + len, Tag());
    p += len;
    if (len & 3) {
        for (u32 i = 0; i < 4 - (len & 3); i++) p++;
    }
    T* t = sp.px;
    t->n = func_002FCD20(&p);
    for (u32 i = 0; i < sp.px->n; i++) {
        func_002FE500(&sp.px->m4, sp.px->mC + sp.px->m8, 1, func_002FCDD0(&p));
    }
    *pp = p;
    return sp;
}
/* CFontConverseGroup_ReadFromStream was func_002FD8E0 (address 0x002FD8E0); evidence: analysis/naming/names.csv */
