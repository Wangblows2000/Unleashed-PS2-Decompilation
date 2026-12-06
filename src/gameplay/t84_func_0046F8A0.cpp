#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
class boost_any_placeholder {
public:
    boost_any_placeholder() {}
    virtual ~boost_any_placeholder();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class boost_any_holder_bool : public boost_any_placeholder {
public:
    u8 v;
    boost_any_holder_bool(u8 x) : v(x) {}
    virtual ~boost_any_holder_bool();
};
struct Holder {
    boost_any_placeholder* p;
    void set(boost_any_placeholder* n) {
        boost_any_placeholder* old = p;
        p = n;
        delete old;
    }
};
struct Str { char pad[12]; };
struct S { u8 p0[0x28]; u8 m28[0x40]; u8 b68; u8 p69[3]; f32 f6C; };
extern "C" char D_007FD010[];
extern "C" u8 D_008723A8;
extern "C" char* D_008723A4;
extern "C" void* func_00164070();
extern "C" s32 func_0016E260(void* q);
extern "C" void func_0016E2C0(void* q, s32 n);
extern "C" f32 func_00164080(S* s);
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_000D2760(void*, s32);
extern "C" char* func_001761D0(void* m, Str* k);
extern "C" void func_0016E760(void* q, Str* k);
extern "C" void func_0046F8A0(S* s) {
    void* q = func_00164070();
    if (!s->b68) {
        if (func_0016E260(q)) {
            func_0016E2C0(q, 1);
            s->b68 = 1;
        }
    }
    if (s->b68 && func_00164080(s) > s->f6C) {
        Str k;
        func_000DCC90(&k, D_007FD010);
        Holder* h = (Holder*)(func_001761D0(s->m28, &k) + 0xC);
        h->set(new boost_any_holder_bool(D_008723A8));
        func_000D2760(&k, -1);
        Str k2;
        func_000DCC90(&k2, D_008723A4);
        func_0016E760(q, &k2);
        func_000D2760(&k2, -1);
    }
}
