// near miss: 47/74 words, temp stack slots (0x40 vs 0x50) and func_001FEE70 arg order
#include "common.h"
struct CC_00200330 {
    s32 m0;
    s32 m4;
    char pad[8];
};
extern "C" void func_00200330(CC_00200330*, s32*, s32*);
struct T1FF310 { s32 a, b, c; };
struct CC_00193BA0 {
    __int128 b;
    CC_00193BA0();
} __attribute__((aligned(16)));
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D6BF0(void*);
extern "C" void func_001FFFB0(CC_00200330*, s32);
extern "C" void func_001FFF20(T1FF310*, s32);
extern "C" void func_001FFE10(T1FF310*, s32);
struct U1FF310 { __int128 b; };
extern "C" U1FF310 func_001FFF90(s32);
struct W1FF310 : public CC_00193BA0 {
    W1FF310(s32 n) { U1FF310 u = func_001FFF90(n); b = u.b; }
};
extern "C" s32 func_001FEE70(CC_00193BA0*, CC_00193BA0*);
extern "C" void func_002022E0();
extern "C" void func_00202920();
extern "C" void func_00202770();
extern "C" CC_00200330* D_00872F8C;
extern "C" T1FF310* D_00872F90;
extern "C" s32 D_00872F88;
static inline void Dt1FF310(CC_00200330* t) {
    if (t) {
        if (t->m4) {
            func_001FFFB0(t, t->m4);
        }
    }
}
static inline void Dt2_1FF310(T1FF310* t) {
    if (t) {
        func_001FFF20(t, 0);
    }
}
extern "C" void func_001FF310() {
    struct { s32 tb; s32 ta; } __attribute__((aligned(16))) t;
    CC_00200330* p;
    if ((p = (CC_00200330*)func_000D6BD0(0x10)) != 0) {
        func_00200330(p, &t.ta, &t.tb);
    }
    CC_00200330* old = D_00872F8C;
    D_00872F8C = p;
    if (old) {
        Dt1FF310(old);
        func_000D6BF0(old);
    }
    T1FF310* q = (T1FF310*)func_000D6BD0(0xC);
    if (q) {
        q->a = 0;
        q->b = 0;
        q->c = 0;
    }
    T1FF310* old2 = D_00872F90;
    D_00872F90 = q;
    if (old2) {
        Dt2_1FF310(old2);
        func_000D6BF0(old2);
    }
    func_001FFE10(D_00872F90, 1);
    W1FF310 a(0);
    W1FF310 b(0);
    D_00872F88 = func_001FEE70(&a, &b);
    func_002022E0();
    func_00202920();
    func_00202770();
}
