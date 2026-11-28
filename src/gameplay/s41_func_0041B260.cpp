#include "common.h"
extern "C" void func_001F8130(int p, int v);
extern "C" int func_001F8160(int p);
extern "C" void func_0041B260(char* self) {
    switch (*(int*)(self + 0x1B0)) {
    case 0:
        func_001F8130(*(int*)(self + 0x1B8), 1);
        break;
    case 1:
        func_001F8130(*(int*)(self + 0x1B8), 0);
        break;
    case 2:
        func_001F8130(*(int*)(self + 0x1B8), !func_001F8160(*(int*)(self + 0x1B8)));
        break;
    }
}
