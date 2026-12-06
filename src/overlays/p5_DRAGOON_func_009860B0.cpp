#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874408;
extern u8 D_0099C5D0[];
extern u8 D_0099C5C0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AFBD0(void* m, s32 h);
}
static inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874408) {
            func_002AF3C0(D_0099C5D0);
            func_00539F80(D_0099C5D0, (void*)func_002AF400, D_0099C5C0);
            D_00874408 = 1;
        }
        D_00873234 = D_0099C5D0;
    }
    return D_00873234;
}
struct E { s32 u0; s32 u4; s32 u8; s32 uC; s32 u10; f32 x14, y18, z1C; s32 i20, i24, i28; bool Is(s32 k) const { return u10 == k; } };
struct It {
    E* p;
    It(E* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    It& operator++() { ++p; return *this; }
    E& operator*() const { return *p; }
    E* operator->() const { return p; }
};
struct V { u32 u0; u32 n; E* base; It begin() { return It(base); } It end() { return It(base + n); } };
template <class I> static inline I find_id(I first, I last, s32 id) {
    while (first != last && !(*first).Is(id)) ++first;
    return first;
}
struct S { u8 p[0x1080]; V v; };
extern "C" void func_0098C530(V* v, It it);
extern "C" void func_009860B0(S* s, s32 id) {
    It r = find_id(s->v.begin(), s->v.end(), id);
    if (r != s->v.end()) {
        func_002AFBD0(GetMgr(), r->uC);
        func_0098C530(&s->v, r);
    }
}
