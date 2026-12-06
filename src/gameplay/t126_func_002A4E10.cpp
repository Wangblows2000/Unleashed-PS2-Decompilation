#include "common.h"
struct P8 { int a, b; };
struct Str { char b[12]; };
extern "C" void* D_00872F70;
extern "C" s32 func_001F5230(void* s, void* k);
extern "C" void func_001F5340(Str* r, void* s, void* k);
extern "C" int SqObject_GetSize(Str* s);
extern "C" void SquirrelObject_GetValueInt(Str* r, Str* s, int i);
extern "C" void sq_pushobject(void* o, P8 p);
struct Tg {};
extern "C" int sq_getinteger_Wrapper4(Tg t, void* o, int i);
extern "C" void func_00119B70(void* o);
extern "C" void SquirrelObject_Destruct(void* s, int f);
extern "C" int func_002A4E10(void* self, void* o, void* k1, int i1, void* k2, int i2, void* k3, int def) {
    if (func_001F5230(o, k1)) {
        int c;
        { Str a; func_001F5340(&a, o, k1); c = i1 < SqObject_GetSize(&a); SquirrelObject_Destruct(&a, -1); }
        if (c) {
            { Str a, b; func_001F5340(&a, o, k1); SquirrelObject_GetValueInt(&b, &a, i1); c = func_001F5230(&b, k2);
              SquirrelObject_Destruct(&b, -1); SquirrelObject_Destruct(&a, -1); }
            if (c) {
                { Str a, b, d; func_001F5340(&a, o, k1); SquirrelObject_GetValueInt(&b, &a, i1); func_001F5340(&d, &b, k2);
                  c = i2 < SqObject_GetSize(&d);
                  SquirrelObject_Destruct(&d, -1); SquirrelObject_Destruct(&b, -1); SquirrelObject_Destruct(&a, -1); }
                if (c) {
                    { Str a, b, d, e; func_001F5340(&a, o, k1); SquirrelObject_GetValueInt(&b, &a, i1); func_001F5340(&d, &b, k2);
                      SquirrelObject_GetValueInt(&e, &d, i2); c = func_001F5230(&e, k3);
                      SquirrelObject_Destruct(&e, -1); SquirrelObject_Destruct(&d, -1); SquirrelObject_Destruct(&b, -1); SquirrelObject_Destruct(&a, -1); }
                    if (c) {
                        Str a, b, d, e, f; func_001F5340(&a, o, k1); SquirrelObject_GetValueInt(&b, &a, i1); func_001F5340(&d, &b, k2);
                        SquirrelObject_GetValueInt(&e, &d, i2); func_001F5340(&f, &e, k3);
                        sq_pushobject(D_00872F70, *(P8*)(f.b + 4));
                        int r = sq_getinteger_Wrapper4(Tg(), D_00872F70, -1);
                        func_00119B70(D_00872F70);
                        SquirrelObject_Destruct(&f, -1); SquirrelObject_Destruct(&e, -1); SquirrelObject_Destruct(&d, -1); SquirrelObject_Destruct(&b, -1); SquirrelObject_Destruct(&a, -1);
                        return r;
                    }
                }
            }
        }
    }
    return def;
}
