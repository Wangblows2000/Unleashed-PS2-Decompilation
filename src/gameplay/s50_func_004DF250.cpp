#include "common.h"
extern "C" void func_004DF420(void* p);
extern "C" void func_004DF570(void* p);
extern "C" void func_004DF2D0(void* p);
extern "C" void func_004DF250(u8* self) {
    switch (self[0x2A0]) {
    case 0:
        func_004DF420(self);
        func_004DF570(self);
        break;
    case 1:
    case 2:
        func_004DF420(self);
        func_004DF2D0(self);
        break;
    }
}
