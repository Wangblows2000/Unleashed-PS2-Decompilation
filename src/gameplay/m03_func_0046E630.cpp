#include "common.h"
struct S46E { char pad[0x2E]; u8 b2E; };
extern "C" void* func_00364F90(S46E* s);
extern "C" s32 func_003654E0(void* p);
extern "C" s32 func_0046E630(S46E* self) {
    switch (func_003654E0(func_00364F90(self))) {
    case 0x2E: self->b2E = 0; break;
    case 0x2F: self->b2E = 3; break;
    case 0x30: self->b2E = 1; break;
    case 0x31: self->b2E = 5; break;
    case 0x32: self->b2E = 6; break;
    case 0x33: self->b2E = 4; break;
    case 0x34: self->b2E = 2; break;
    case 0x35: self->b2E = 7; break;
    }
    switch (self->b2E) {
    case 0: return 6;
    case 3: return 5;
    case 1: return 2;
    case 5: return 7;
    case 6: return 3;
    case 4: return 4;
    case 2: return 8;
    }
    return -1;
}
