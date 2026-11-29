#include "common.h"
// Mode switch: sets two state values on the object returned by func_002864C0(self).
extern "C" void* func_002864C0(void* self);
extern "C" void func_00287FE0(void* o, int v);
extern "C" void func_00287FF0(void* o, int v);
extern "C" void func_0021D7D0(void* self, u32 mode) {
    switch (mode) {
    case 1:
        func_00287FE0(func_002864C0(self), 0);
        func_00287FF0(func_002864C0(self), 2);
        break;
    case 2:
        func_00287FE0(func_002864C0(self), 3);
        func_00287FF0(func_002864C0(self), 2);
        break;
    case 3:
        func_00287FE0(func_002864C0(self), 1);
        func_00287FF0(func_002864C0(self), 2);
        break;
    case 5:
        func_00287FE0(func_002864C0(self), 2);
        func_00287FF0(func_002864C0(self), 0);
        break;
    case 7:
        func_00287FE0(func_002864C0(self), 2);
        func_00287FE0(func_002864C0(self), 3);
        break;
    case 6:
        func_00287FE0(func_002864C0(self), 2);
        func_00287FE0(func_002864C0(self), 1);
        break;
    case 4:
        func_00287FE0(func_002864C0(self), 2);
        func_00287FE0(func_002864C0(self), 1);
        break;
    case 0:
        func_00287FE0(func_002864C0(self), 1);
        break;
    }
}
