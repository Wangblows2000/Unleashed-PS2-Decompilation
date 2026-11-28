#include "common.h"
extern "C" int func_0018F280(char* self, int k) {
    if (*(u8*)(self + 0x380)) {
        switch (k) {
        case 0: return *(int*)(self + 0x4D4);
        case 1: return *(int*)(self + 0x4DC);
        case 2: return *(int*)(self + 0x4E4);
        case 3: return *(int*)(self + 0x4EC);
        }
    } else {
        switch (k) {
        case 0: return *(int*)(self + 0x4B4);
        case 1: return *(int*)(self + 0x4BC);
        case 2: return *(int*)(self + 0x4C4);
        case 3: return *(int*)(self + 0x4CC);
        }
    }
    return 0;
}
