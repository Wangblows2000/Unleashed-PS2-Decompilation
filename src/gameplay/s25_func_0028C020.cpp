#include "common.h"
extern "C" void func_0028C020(void* p, s32 sz) {
    switch (sz) {
    case 2: {
        u16 v = *(u16*)p;
        *(u16*)p = ((v & 0xFF00) >> 8) | ((v & 0xFF) << 8);
        break; }
    case 4: {
        u32 v = *(u32*)p;
        *(u32*)p = ((v & 0xFF000000) >> 24) | ((v & 0xFF0000) >> 8) | ((v & 0xFF00) << 8) | ((v & 0xFF) << 24);
        break; }
    }
}
