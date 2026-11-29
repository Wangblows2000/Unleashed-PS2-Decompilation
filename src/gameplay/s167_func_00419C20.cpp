#include "common.h"
extern "C" void func_00419CC0(char* s, int a, int f);
extern "C" void func_00419ED0(char* s, int a, int f);
extern "C" void func_00419C20(char* s, int a) {
    switch (*(int*)(s + 0x1A4)) {
    case 0: func_00419CC0(s, a, 1); break;
    case 1: func_00419ED0(s, a, 1); break;
    }
}
