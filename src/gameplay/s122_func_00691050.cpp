#include "common.h"
extern "C" void func_00501290(void* p);
extern "C" void func_00691050(char* t) {
    int i;
    switch (*(u8*)(t + 0x21)) {
    case 0:
        *(f32*)(t + 0x94) = 0;
        for (i = 1; i < 4; i++) t[0x20 + i] = 0;
        t[0x21] = 1;
        break;
    case 1:
        if (!(*(f32*)(t + 0x94) < 15.0f)) {
            for (i = 1; i < 4; i++) t[0x20 + i] = 0;
            t[0x21] = 2;
        }
        break;
    case 2:
        func_00501290(*(void**)(t + 0x28));
        for (i = 0; i < 4; i++) t[0x20 + i] = 0;
        t[0x20] = 4;
        break;
    }
}
