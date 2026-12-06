#include "common.h"
extern "C" u8 D_00873318;
extern "C" int func_001F46C0(void*);
extern "C" int func_001F4B40(int);
extern "C" void func_001F5A30(void*, int, int);
extern "C" int SquirrelObject_OperatorAssign(int, void*);
extern "C" void SquirrelObject_CopyConstruct(void*, void*);
extern "C" void func_001F4700(void*, int);
extern "C" int func_0030A630(void* o, int* b) {
    if (D_00873318) {
        return func_001F46C0(o);
    }
    if (func_001F4B40(*b)) {
        return func_001F46C0(o);
    }
    char t40[16];
    char t30[16];
    func_001F5A30(t40, *b, 0);
    func_001F46C0(t30);
    SquirrelObject_OperatorAssign(*b, t30);
    func_001F4700(t30, -1);
    SquirrelObject_CopyConstruct(o, t40);
    func_001F4700(t40, -1);
    return 0;
}
