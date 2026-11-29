#include "common.h"
extern char D_0087C320[];
extern "C" int func_000E6890(void*);
class UnkVirt_002C3E10 { public: char pad[8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
 virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual int v28(s8, int); };
extern "C" UnkVirt_002C3E10* func_002C3480(void*);
extern "C" int func_002C3340(int);
extern "C" void func_002C38B0(void*, int, int);
struct T { char p0[0x20]; s8 b20; char p1[0x28 - 0x21]; int f28; char p2[4]; int f30, f34, f38, f3C; };
extern "C" void func_002C3E10(T* t, int n) {
    int s = n * func_000E6890(D_0087C320) / 30;
    if (s <= 0) s = 1;
    switch (t->f28) {
    case 3: case 4: case 5:
        func_002C38B0(t, 5, 0);
        t->f34 = 0; t->f38 = s; t->f3C = s;
        t->f30 = func_002C3340((int)(f32)func_002C3480(t)->v28(t->b20, 2));
        break;
    }
}
