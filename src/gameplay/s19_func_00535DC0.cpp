#include "common.h"
extern "C" s32 func_00535DC0(char* p) {
    switch (*(u16*)(p + 8) & 0xFF00) {
    case 0x6200: case 0x6300: case 0x6400: case 0x6500: return 1;
    }
    return 0;
}
