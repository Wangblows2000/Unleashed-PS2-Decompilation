#include "common.h"
struct P8 { int a, b; };
struct Sm { char b[16]; };
extern "C" char D_007D2880[];
extern "C" int func_00119AD0(void* L);
extern "C" int sq_getinstanceup_Wrapper6(void* L, int i);
extern "C" void* func_00224C90(void* L, int i);
extern "C" void func_0030A2B0(Sm* r, void* p, void* a, void* b);
extern "C" void sq_pushobject(void* L, P8 v);
extern "C" void SquirrelObject_Destruct(void* s, int f);
extern "C" void SquirrelObject_Construct(Sm* s);
extern "C" int func_0030A710(void* out, void* L, int i);
extern "C" int func_0030A730(void* out, void* L, int i);
struct Z {};
static inline bool getp(void* L, int i, void** out, Z) {
    if (sq_getinstanceup_Wrapper6(L, i)) {
        *out = func_00224C90(L, i);
        return true;
    }
    return false;
}
extern "C" int func_0030A0C0(void* L) {
    int n = func_00119AD0(L);
    if (n == 2) {
        void* p;
        if (getp(L, 2, &p, Z())) {
            Sm t;
            func_0030A2B0(&t, p, D_007D2880, 0);
            sq_pushobject(L, *(P8*)(t.b + 4));
            SquirrelObject_Destruct(&t, -1);
            return 1;
        }
    } else if (n == 3) {
        void* v;
        void* p;
        if (getp(L, 2, &p, Z()) && func_0030A710(&v, L, 3)) {
            Sm t;
            func_0030A2B0(&t, p, v, 0);
            sq_pushobject(L, *(P8*)(t.b + 4));
            SquirrelObject_Destruct(&t, -1);
            return 1;
        }
    } else if (n == 4) {
        Sm s;
        void* v;
        void* p;
        SquirrelObject_Construct(&s);
        if (getp(L, 2, &p, Z()) && func_0030A710(&v, L, 3) && func_0030A730(&s, L, 4)) {
            Sm t;
            func_0030A2B0(&t, p, v, &s);
            sq_pushobject(L, *(P8*)(t.b + 4));
            SquirrelObject_Destruct(&t, -1);
            SquirrelObject_Destruct(&s, -1);
            return 1;
        }
        SquirrelObject_Destruct(&s, -1);
    }
    return -1;
}
