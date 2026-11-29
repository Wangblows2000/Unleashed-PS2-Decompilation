#include "common.h"
extern char D_0087C320[];
extern "C" int func_000E6890(void*);
class UnkVirt_002C3FA0 { public: char pad[8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
 virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual int v28(s8, int); };
extern "C" UnkVirt_002C3FA0* func_002C3480(void*);
extern "C" int func_002C3340(int);
struct T { char p0[0x20]; s8 b20; char p1[0x44 - 0x21]; int f44, f48, f4C, f50, f54, f58, f5C; };
extern "C" void func_002C3FA0(T* t, int n) {
    int s = n * func_000E6890(D_0087C320) / 30;
    if (s <= 0) s = 1;
    if (t->f54 == 0) {
        UnkVirt_002C3FA0* o = func_002C3480(t);
        t->f44 = func_002C3340((int)(f32)o->v28(t->b20, 2));
    }
    t->f54 = 1; t->f48 = 0; t->f4C = s; t->f50 = s; t->f5C = 7;
}
