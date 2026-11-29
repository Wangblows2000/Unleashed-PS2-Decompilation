#include "common.h"
extern "C" int func_00404310(void*, void*);
extern "C" int func_00404330(void*, void*);
extern "C" int func_00404370(void*, void*);
extern "C" int func_00404250(void* self, char* p) {
    int r = 0;
    for (int i = 0; i < 4; i++) {
        char* e = p + (i << 3);
        switch (*(int*)(e + 0xA4)) {
        case 1: r = func_00404310(self, e + 0xA8); break;
        case 2: r = func_00404330(self, e + 0xA8); break;
        case 3: r = func_00404370(self, e + 0xA8); break;
        default: break;
        }
        if (r == 1) return 1;
    }
    return 0;
}
