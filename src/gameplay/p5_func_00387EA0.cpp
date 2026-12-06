#include "common.h"

extern "C" int func_00185FD0(int);
extern "C" int func_002D6230(int);

extern "C" int func_00387EA0(char* self) {
    int x = func_002D6230(*(int*)(self + 0x20));
    int r = 0xC;
    switch (func_00185FD0(x)) {
    case 0:
        r = 0xC;
        break;
    case 1:
        r = -1;
        break;
    case 2:
        break;
    }
    return r;
}
