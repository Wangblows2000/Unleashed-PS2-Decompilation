#include "common.h"
struct O { char p0[0x1E6]; u16 f1E6; };
extern "C" void* D_00872F48;
extern "C" void func_001EE0A0(void*, int, int);
extern "C" int func_00420340();
extern "C" int func_00420550(int);
extern "C" void func_0041FB30(int, int, int);
extern "C" int* func_00420530(int);
extern "C" void func_003EF880(O* s) {
    func_001EE0A0(D_00872F48, 5, s->f1E6);
    func_0041FB30(func_00420550(func_00420340()), s->f1E6, 1);
    int* p = func_00420530(func_00420340());
    *p = *p + 1;
}
