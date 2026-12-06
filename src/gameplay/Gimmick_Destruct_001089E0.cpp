#include "common.h"
struct Node { Node* prev; Node* next; };
struct It { Node* p; It(Node* x) : p(x) {} It(const It& o) : p(o.p) {} };
struct L { u32 n; Node node; It begin() { return It(node.next); } It end() { return It(&node); } };
extern "C" {
extern u8 D_0084AEA0[], D_0084AED0[];
It func_00109B10(L* l, It a, It b);
void func_00109270(void* s);
void func_00108F90(void* s);
void func_00109780(void* s);
void SetObjectCharacter_Destruct(void* s, s32 f);
void func_000D6BF0(void* p);
}
static inline void D3(L* l) { if (l) func_00109B10(l, l->begin(), l->end()); }
static inline void D2(L* l) { if (l) D3(l); }
static inline void D1(L* l) { if (l) D2(l); }
extern "C" char* Gimmick_Destruct(char* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_0084AEA0;
        *(void**)(self + 0x48) = D_0084AED0;
        func_00109270(self);
        func_00108F90(self);
        func_00109780(self);
        D1((L*)(self + 0x154));
        D1((L*)(self + 0x148));
        D1((L*)(self + 0x13C));
        D1((L*)(self + 0x130));
        D1((L*)(self + 0x124));
        D1((L*)(self + 0x118));
        D1((L*)(self + 0x10C));
        D1((L*)(self + 0x100));
        SetObjectCharacter_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* Gimmick_Destruct was func_001089E0 (address 0x001089E0); evidence: analysis/naming/names.csv */
