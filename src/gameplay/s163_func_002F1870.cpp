#include "common.h"
extern "C" void func_002F18E0(int*);
extern "C" void func_002F1870(int* p, int f) {
    if (*p) {
        switch (f) {
        case 0: func_002F18E0(p); break;
        }
    }
}
