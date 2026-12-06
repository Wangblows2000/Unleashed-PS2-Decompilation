#include "common.h"
extern "C" f32 D_008711B8;
extern "C" int func_001E4F70(void*);
extern "C" int func_001E4F00(void*, int);
extern "C" void func_001E4F40(void*, int);
extern "C" void func_001E4FE0(void*, int, int, f32);
extern "C" void func_001E4FC0(void*, int);
extern "C" void func_001E4D60(void* s, int id, int c, int unused, int mode) {
    if (func_001E4F70(s)) {
        bool go = false;
        switch (mode) {
        case 2:
            if (!func_001E4F00(s, id)) {
                func_001E4F40(s, id);
                go = true;
            }
            break;
        case 1:
        case 0:
            go = true;
            break;
        }
        if (go) {
            func_001E4FE0(s, 2, 2, D_008711B8);
            func_001E4FC0(s, 1);
        }
    } else {
        bool go = false;
        switch (mode) {
        case 2:
            if (c) {
                func_001E4F40(s, id);
                go = true;
            }
            break;
        case 1:
        case 0:
            go = true;
            break;
        }
        if (go) {
            func_001E4FE0(s, 2, 2, D_008711B8);
            func_001E4FC0(s, 1);
        }
    }
}
