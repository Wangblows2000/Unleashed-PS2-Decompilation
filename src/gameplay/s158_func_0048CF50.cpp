#include "common.h"
extern "C" void func_000D6C10(void*);
extern "C" void func_000D6700(void*);
extern "C" void func_00539630(void*, void (*)());
extern "C" void CVector_Destruct86();
extern "C" void CVector_Destruct();
extern "C" void func_0067ECC8(void*, int, int);
struct E { char p[4]; u16 h4; };
struct X { void** p0; void* p4; void* p8; int pc; u32 n10; };
class D { public: char pad[0x1C]; virtual ~D(); };
struct T { char p0[0xC]; E** a0c; u32 n10; X* arr[5]; D* p28; };
extern "C" void func_0048CF50(T* s) {
    for (u32 i = 0; i < s->n10; i++) {
        s->a0c[i]->h4 |= 1;
    }
    if (s->a0c) {
        func_000D6C10(s->a0c);
        s->a0c = 0;
    }
    for (int i = 0; i < 5; i++) {
        if (s->arr[i]) {
            for (u32 j = 0; j < s->arr[i]->n10; j++) {
                if (s->arr[i]->p0[j]) {
                    func_00539630(s->arr[i]->p0[j], CVector_Destruct86);
                    s->arr[i]->p0[j] = 0;
                }
            }
            if (s->arr[i]->p0) { func_000D6C10(s->arr[i]->p0); s->arr[i]->p0 = 0; }
            if (s->arr[i]->p4) { func_000D6C10(s->arr[i]->p4); s->arr[i]->p4 = 0; }
            if (s->arr[i]->p8) { func_00539630(s->arr[i]->p8, CVector_Destruct); s->arr[i]->p8 = 0; }
            if (s->arr[i]) { func_000D6700(s->arr[i]); s->arr[i] = 0; }
        }
    }
    if (s->p28) {
        delete s->p28;
        s->p28 = 0;
    }
    func_0067ECC8((char*)s + 0x14, 0, 0x14);
}
