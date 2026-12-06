#include "common.h"
struct P8 { int a, b; };
struct Sm { char b[12]; };
struct Str { char b[16]; };
extern "C" char D_007BFA90[], D_007BFAC0[], D_007BFAD0[];
extern "C" void func_0011AB60(P8* p);
extern "C" void func_0011A930(void* o, int a, P8* p);
extern "C" void SquirrelObject_ConstructFromHandle(Sm* s, P8 p);
extern "C" void sq_getstring(void* o, int i, void* out);
extern "C" int func_001F4F90(Sm* s, char* k, int** out, int z);
extern "C" int sq_throwerror(void* o, char* s);
extern "C" void SquirrelObject_Destruct(void* s, int f);
extern "C" void func_001F5720(Sm* s, int* out);
extern "C" int func_001F56B0(Sm* s, int z);
extern "C" void func_001F5340(Sm* r, Sm* a, char* b);
extern "C" int func_001F4DF0(Sm* s, int v);
extern "C" void func_00680420(char* s);
extern "C" int getInstanceVarInfo(int* ctx, int** po, int* res) {
    int* out;
    int id;
    char* name;
    Sm a;
    Sm b;
    P8 u;
    P8 t;
    char buf[0x108];
    if (ctx[0] > 0) { func_0011AB60(&t); func_0011A930((void*)ctx[1], 1, &t); }
    int tb = ((volatile int*)&t)[1]; int ta = ((volatile int*)&t)[0]; ((volatile int*)&u)[1] = tb; ((volatile int*)&u)[0] = ta;
    SquirrelObject_ConstructFromHandle(&a, u);
    name = 0;
    if (ctx[0] >= 2) {
        sq_getstring((void*)ctx[1], 2, &name);
    }
    buf[0] = 0;
    char* k = buf + 1;
    k[0] = 0;
    k[0] = '_';
    k[1] = 'v';
    int i;
    for (i = 0; (bool)name[i] && i < 0xFF; i++) {
        k[i + 2] = name[i];
    }
    k[i + 2] = 0;
    out = 0;
    if (!func_001F4F90(&a, k, &out, 0)) {
        int r = sq_throwerror((void*)ctx[1], D_007BFA90);
        SquirrelObject_Destruct(&a, -1);
        return r;
    }
    int* o = out;
    *po = o;
    int v;
    if ((*(s16*)((char*)o + 0x12) & 6) == 0) {
        func_001F5720(&a, &id);
        if (id != (*po)[2]) {
            func_001F5340(&b, &a, D_007BFAC0);
            v = func_001F4DF0(&b, (*po)[2]);
            if (!v) func_00680420(D_007BFAD0);
            SquirrelObject_Destruct(&b, -1);
        } else {
            v = func_001F56B0(&a, 0);
        }
        v += **po;
    } else {
        v = *o;
    }
    *res = v;
    SquirrelObject_Destruct(&a, -1);
    return 0;
}
/* getInstanceVarInfo was func_001F37D0 (address 0x001F37D0); evidence: analysis/naming/names.csv */
