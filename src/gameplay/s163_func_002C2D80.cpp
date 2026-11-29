#include "common.h"
extern "C" void func_006AE3B8(int);
extern "C" void func_002C2D80(char* p, int a) {
    switch (a) {
    case 1:
        func_006AE3B8(1);
        *(int*)(p + 0x34) = 1;
        break;
    default:
        func_006AE3B8(0);
        *(int*)(p + 0x34) = 0;
        break;
    }
}
