#include "common.h"
struct E2 { char b[0x30]; };
struct Al2;
extern "C" E2** func_00349C40(void*);
extern "C" Al2* func_00349C20(void*);
extern "C" void func_00349C00(void*);
extern "C" void func_000D6BF0(void*);
extern "C" void func_0034C0F0(Al2*, E2*);
struct Al2 { void deallocate(E2* p) { func_000D6BF0(p); } };
struct V4 {
    char pad[4]; u32 n; E2* d;
    E2*& data() { return d; }
    void clear() {
        E2* b = *func_00349C40(this);
        E2* e = b + n;
        while (e > b) {
            func_0034C0F0(func_00349C20(this), --e);
        }
        n = 0;
    }
    ~V4() {
        clear();
        if (data()) {
            func_00349C00(this);
            E2* q = *func_00349C40(this);
            Al2* a = func_00349C20(this);
            Al2* a2 = a;
            func_000D6BF0(q);
        }
    }
};
struct V3 : V4 { ~V3() {} };
struct V2 : V3 { ~V2() {} };
struct V1 : V2 { ~V1() {} };
struct Elem { char pad[0x20]; V1 v; char pad2[4]; };
inline void destroy(Elem* p) { p->~Elem(); }
struct CD_0034BEF0 {
    char pad[4]; u32 n; Elem* d;
    Elem*& data() { return d; }
    ~CD_0034BEF0();
};
CD_0034BEF0::~CD_0034BEF0() {
    Elem* b = data();
    Elem* e = b + n;
    while (e > b) {
        destroy(--e);
    }
    n = 0;
    if (data()) {
        void* q = data();
        func_000D6BF0(q);
    }
}
