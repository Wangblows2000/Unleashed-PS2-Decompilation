#include "common.h"
extern "C" void HeapStack_Push(int a);
extern "C" void HeapStack_Pop();
extern "C" void func_00681230(void* d, void* s);
extern "C" void func_000FD190(void* p);
extern "C" void func_000FD460(void* p, int a, int b, int c, int d);
extern "C" int func_000FD610(void* p);
extern "C" u8 D_007A94C0[];
extern "C" int func_0010D150(char* self) {
    int r = 0;
    char buf[0x100];
    HeapStack_Push(1);
    switch (*(u8*)(self + 0x85)) {
    case 0:
        func_00681230(buf, D_007A94C0);
        func_000FD190(self + 0x2C);
        func_000FD460(self + 0x2C, 2, 1, 0, 0);
        *(u8*)(self + 0x85) = *(u8*)(self + 0x85) + 1;
        break;
    case 1:
        if (func_000FD610(self + 0x2C) != 0) {
            r = 1;
            *(u8*)(self + 0x85) = *(u8*)(self + 0x85) + 1;
        }
        break;
    default:
        r = 1;
        break;
    }
    HeapStack_Pop();
    return r;
}
