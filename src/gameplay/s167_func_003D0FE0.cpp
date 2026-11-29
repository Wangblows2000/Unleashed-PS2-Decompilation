#include "common.h"
extern "C" void func_003D1CF0(char* s, int f);
extern "C" void func_003D0FE0(char* s, int b) {
    if (b) {
        switch (*(int*)(s + 0x214)) { case 0: case 2: func_003D1CF0(s, 1); break; }
    } else {
        func_003D1CF0(s, 0);
    }
}
