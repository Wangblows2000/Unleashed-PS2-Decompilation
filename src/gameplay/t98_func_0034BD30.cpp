#include "common.h"
struct CD_00341DD0 { char pad[0x30]; ~CD_00341DD0(); };
extern "C" void* func_00349C20(void*);
extern "C" void func_0034BED0(void*);
extern "C" void func_0034BEB0(void*);
extern "C" void func_000D6BF0(void*);
struct V4 {
    char pad[4]; u32 n; CD_00341DD0* d;
    CD_00341DD0*& data() { return d; }
    void clear() {
        CD_00341DD0* b = data();
        CD_00341DD0* e = b + n;
        while (e > b) {
            --e;
            CD_00341DD0* p = e;
            void* a = func_00349C20(this);
            p->~CD_00341DD0();
        }
        n = 0;
    }
    ~V4() {
        clear();
        if (data()) {
            func_0034BED0(this);
            void* q = data();
            func_0034BEB0(this);
            func_000D6BF0(q);
        }
    }
};
struct V3 : V4 { ~V3() {} };
struct V2 : V3 { ~V2() {} };
struct V1 : V2 { ~V1() {} };
struct Elem { char pad[0x20]; V1 v; char pad2[4]; };
struct Outer {
    char pad[4]; u32 n; Elem* d;
    Elem*& data() { return d; }
};
inline void destroy(Elem* p) { p->~Elem(); }
extern "C" void func_0034BD30(Outer* o) {
    Elem* b = o->data();
    Elem* e = b + o->n;
    while (e > b) {
        destroy(--e);
    }
    o->n = 0;
}
