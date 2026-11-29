#include "common.h"
extern "C" void func_002F18B0(int*);
extern "C" void func_002F1830(int* p, int f) {
    if (*p) {
        switch (f) {
        case 0: func_002F18B0(p); break;
        }
    }
}
