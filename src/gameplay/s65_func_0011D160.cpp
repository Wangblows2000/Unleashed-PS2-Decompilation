#include "common.h"
extern "C" void func_00118F20(void*);
extern "C" void func_00116C00(void*, void*, int);
extern "C" void func_00117E60(void*, int, int);
extern "C" void func_00118070(void*, int, int);
extern "C" void func_001181E0(void*, int, int);
extern "C" void func_00119B90(void*, int, int);
extern "C" void func_00116CB0(void*, int);
extern "C" void func_00119B60(void*, int);
struct E { void* a; int b; int c; int d; };
extern E D_0075A220[];
extern "C" u8 D_007AAF30[], D_007AAF40[], D_007AAF58[], D_007AAF68[];
extern "C" void func_0011D160(void* self) {
    int i = 0;
    E* s0;
    func_00118F20(self);
    goto test;
body:
    func_00116C00(self, s0->a, -1);
    func_00117E60(self, s0->b, 0);
    func_00118070(self, -1, (int)s0->a);
    func_001181E0(self, s0->c, s0->d);
    func_00119B90(self, -3, 0);
    i++;
test:
    s0 = &D_0075A220[i];
    if (s0->a != 0) goto body;
    func_00116C00(self, D_007AAF30, -1);
    func_00116C00(self, D_007AAF40, -1);
    func_00119B90(self, -3, 0);
    func_00116C00(self, D_007AAF58, -1);
    func_00116CB0(self, 1);
    func_00119B90(self, -3, 0);
    func_00116C00(self, D_007AAF68, -1);
    func_00116CB0(self, 4);
    func_00119B90(self, -3, 0);
    func_00119B60(self, 1);
}
