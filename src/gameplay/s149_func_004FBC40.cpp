#include "common.h"
extern int D_00872F48;
extern "C" int func_001ED970(int);
extern "C" int func_004BE310(int);
extern "C" int func_00513750(int);
extern "C" void func_004FC220(char*, int);
extern "C" void func_00513A00(int, int, int, int, int);
extern "C" void func_004BE910(int, int, int, int);
extern "C" void func_004FBC40(char* t) {
    int s = func_001ED970(D_00872F48);
    if (func_004BE310(s)) return;
    if (func_00513750(s)) return;
    func_004FC220(t, 2);
    if (s) {
        switch (*(int*)(t + 0xC)) {
        case 0: func_00513A00(s, 0xD, 6, -1, -1); break;
        case 1: func_00513A00(s, 0xE, 6, -1, -1); break;
        case 6: func_004BE910(s, 0, 0xE, 1); break;
        case 2: func_00513A00(s, 0x15, 6, -1, -1); break;
        case 3: func_00513A00(s, 0x16, 6, -1, -1); break;
        case 4: func_00513A00(s, 0x17, 6, -1, -1); break;
        case 5: func_00513A00(s, 0x18, 6, -1, -1); break;
        }
    }
}
