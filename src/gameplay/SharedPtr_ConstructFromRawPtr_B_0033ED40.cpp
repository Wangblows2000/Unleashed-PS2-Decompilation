#include "common.h"
extern "C" char D_0084A720[];
extern "C" char D_0084A660[];
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_000F1B70(void* p, void* q);
extern "C" void func_000E9D30(void* a, void* b, void* c);
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
extern "C" void func_000D15C0(void* a);
static inline void mid(char* t) { if (t) { char* q = *(char**)(t + 4); if (q) func_000F1B70(t, q); } }
static inline void dd(char* t) { if (t) { mid(t); func_000D6BF0(t); } }
struct Obj { void* p; char* cnt; };
extern "C" Obj* SharedPtr_ConstructFromRawPtr_B(Obj* self, char* a1) {
    self->p = a1;
    self->cnt = 0;
    char* c = (char*)func_000D6BD0(0x20);
    if (c) {
        *(void**)(c + 0x10) = D_0084A720;
        *(long*)c = 1;
        *(long*)(c + 8) = 1;
        *(void**)(c + 0x10) = D_0084A660;
        *(char**)(c + 0x18) = a1;
    }
    self->cnt = c;
    if (!c) {
        dd(a1);
        std_bad_alloc e;
        func_000D15C0(&e);
    }
    func_000E9D30(&self->cnt, a1, a1);
    return self;
}
/* SharedPtr_ConstructFromRawPtr_B was func_0033ED40 (address 0x0033ED40); evidence: analysis/naming/names.csv */
