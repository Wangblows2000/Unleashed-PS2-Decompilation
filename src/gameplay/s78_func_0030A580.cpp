#include "common.h"
extern "C" u8 D_00873318;
extern "C" int func_001F46C0(void*);
extern "C" void func_001F5800();
extern "C" void func_001F5750(int);
extern "C" void func_00308630(void*);
extern "C" void func_001F5920(void*, int, int);
extern "C" int SquirrelObject_OperatorAssign(int, void*);
extern "C" void SquirrelObject_CopyConstruct(void*, int);
extern "C" void func_001F4700(void*, int);
extern "C" int func_0030A580(void* o, int* b, int c, int d) {
    if (D_00873318) {
        return func_001F46C0(o);
    }
    func_001F5800();
    func_001F5750(0);
    func_00308630(b);
    char tmp[16];
    func_001F5920(tmp, c, d);
    SquirrelObject_CopyConstruct(o, SquirrelObject_OperatorAssign(*b, tmp));
    func_001F4700(tmp, -1);
    return 0;
}
