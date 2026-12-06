#include "common.h"
extern "C" void func_000F98C0(void*, const void*);
struct Str {
    u32 w[3];
    Str(const Str& o) { func_000F98C0(this, &o); }
};
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" char* D_0077F760[];
extern "C" char D_007C57E0[];
extern "C" char D_007A8EB0[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560();
extern "C" void* func_000D6BD0(u32);
extern "C" void func_000D6BF0(void*);
extern "C" void func_000D26F0(void*);
struct Vec {
    u32 cap;
    u32 size;
    Str* data;
    Vec() : cap(0), size(0), data(0) {}
    ~Vec() { func_000D26F0(this); if (data) func_000D6BF0(data); }
    void swap(Vec& o) {
        if (this != &o) {
            u32 t = cap; cap = o.cap; o.cap = t;
            Str* d = data; data = o.data; o.data = d;
            u32 z = size; size = o.size; o.size = z;
        }
    }
};
extern "C" void StdVectorString_Reserve(Vec* v, u32 n) {
    if (v->cap < n) {
        if (n > 0x15555555) {
            func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007C57E0);
            func_0067B560();
        }
        Vec tmp;
        Str* p = (Str*)func_000D6BD0(n * 12);
        if (!p) {
            func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007A8EB0);
            func_0067B560();
        }
        tmp.cap = n;
        tmp.data = p;
        Str* s = v->data;
        Str* e = s + v->size;
        for (; s < e; s++, p++) {
            new (p) Str(*s);
            tmp.size++;
        }
        tmp.swap(*v);
    }
}
/* StdVectorString_Reserve was func_00220ED0 (address 0x00220ED0); evidence: analysis/naming/names.csv */
