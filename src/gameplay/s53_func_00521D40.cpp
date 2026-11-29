#include "common.h"
extern "C" void func_005220B0(int, int);
extern "C" void func_00521E60(int, int);
extern "C" void func_00521F40(int, int);
extern "C" void func_00521FF0(int, int);
extern "C" void func_00521D40(int a, int* p) {
    switch (p[0]) {
    case 0xC3F: func_005220B0(a, p[1]); break;
    case 0xFF: func_00521E60(a, p[1]); break;
    case 0x17F: func_00521F40(a, p[1]); break;
    case 0x27F: func_00521FF0(a, p[1]); break;
    }
}
