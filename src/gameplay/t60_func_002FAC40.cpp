#include "common.h"
struct It { void* p; };
struct E { int a; char pad[0x38]; };
struct S { char pad[0x48]; E* arr; int n; };
extern "C" void func_001E9FD0(It* r, void* list, It* pos, E* e);
extern "C" void func_002FAC40(S* s, char* list) {
    for (int i = 0; i < s->n; i++) {
        E* e = &s->arr[i];
        if (e->a) {
            It r;
            It t;
            t.p = list + 4;
            func_001E9FD0(&r, list, &t, e);
        }
    }
}
