#include "common.h"
extern "C" s32 func_00286520(void*);
extern "C" void* func_002864C0(void*);
extern "C" void func_00287FE0(void*, s32);
extern "C" void func_00287FF0(void*, s32);
extern "C" void func_00219640(void* self, void* o, u32 m) {
    if (!func_00286520(o)) return;
    switch (m) {
    case 1:
        func_00287FE0(func_002864C0(o), 0);
        func_00287FF0(func_002864C0(o), 2);
        break;
    case 2:
        func_00287FE0(func_002864C0(o), 3);
        func_00287FF0(func_002864C0(o), 2);
        break;
    case 3:
        func_00287FE0(func_002864C0(o), 1);
        func_00287FF0(func_002864C0(o), 2);
        break;
    case 5:
        func_00287FE0(func_002864C0(o), 2);
        func_00287FF0(func_002864C0(o), 0);
        break;
    case 7:
        func_00287FE0(func_002864C0(o), 2);
        func_00287FE0(func_002864C0(o), 3);
        break;
    case 6:
        func_00287FE0(func_002864C0(o), 2);
        func_00287FE0(func_002864C0(o), 1);
        break;
    case 4:
        func_00287FE0(func_002864C0(o), 2);
        func_00287FE0(func_002864C0(o), 1);
        break;
    case 0:
        func_00287FE0(func_002864C0(o), 1);
        break;
    }
}
