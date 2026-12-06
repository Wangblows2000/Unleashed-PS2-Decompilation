#include "common.h"
extern "C" void func_00118F20(void*);
extern "C" void sq_pushstring(void*, void*, int);
extern "C" void func_00117E60(void*, int, int);
extern "C" void sq_setnativeclosurename(void*, int, int);
extern "C" void sq_setparamscheck(void*, int, int);
extern "C" void sq_newslot(void*, int, int);
extern "C" void func_00116CB0(void*, int);
extern "C" void func_00119B60(void*, int);
struct E { void* a; int b; int c; int d; };
extern E D_0075A220[];
extern "C" u8 D_007AAF30[], D_007AAF40[], D_007AAF58[], D_007AAF68[];
extern "C" void sq_base_register(void* self) {
    int i = 0;
    E* s0;
    func_00118F20(self);
    goto test;
body:
    sq_pushstring(self, s0->a, -1);
    func_00117E60(self, s0->b, 0);
    sq_setnativeclosurename(self, -1, (int)s0->a);
    sq_setparamscheck(self, s0->c, s0->d);
    sq_newslot(self, -3, 0);
    i++;
test:
    s0 = &D_0075A220[i];
    if (s0->a != 0) goto body;
    sq_pushstring(self, D_007AAF30, -1);
    sq_pushstring(self, D_007AAF40, -1);
    sq_newslot(self, -3, 0);
    sq_pushstring(self, D_007AAF58, -1);
    func_00116CB0(self, 1);
    sq_newslot(self, -3, 0);
    sq_pushstring(self, D_007AAF68, -1);
    func_00116CB0(self, 4);
    sq_newslot(self, -3, 0);
    func_00119B60(self, 1);
}
/* sq_base_register was func_0011D160 (address 0x0011D160); evidence: analysis/naming/names.csv */
