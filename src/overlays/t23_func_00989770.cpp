#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_00874410;
extern u8 D_0099C640[];
extern u8 D_0099C628[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
}
static inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_00874410) {
            func_002C2510(D_0099C640);
            func_00539F80(D_0099C640, (void*)func_002C2570, D_0099C628);
            D_00874410 = 1;
        }
        D_00873264 = (Mgr1*)D_0099C640;
    }
    return D_00873264;
}
struct E {
    s32 h; s32 id;
    E() { char* q = (char*)this; int n = 8; if (q) { do { *q++ = 0; } while (--n); } }
    bool operator==(const E& o) const { return id == o.id; }
};
struct It {
    E* p;
    It(E* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    It& operator++() { ++p; return *this; }
    E& operator*() const { return *p; }
};
struct V { u32 u0; u32 n; E* base; It begin() { return It(base); } It end() { return It(base + n); } };
template <class I, class T> static inline I find(I first, I last, const T& v) {
    while (first != last && !(*first == v)) ++first;
    return first;
}
struct S { u8 p[0x108C]; V v; };
extern "C" void func_0098CB50(V* v, It it);
extern "C" void func_00989770(S* s, s32 id) {
    E key;
    key.id = id;
    It r = find(s->v.begin(), s->v.end(), key);
    if (r != s->v.end()) {
        s32 h = (*r).h;
        Mgr1* m = GetMgr1();
        if (m && m->on && m->impl) func_002C5000(m->impl, h, -1, -1);
        func_0098CB50(&s->v, r);
    }
}
