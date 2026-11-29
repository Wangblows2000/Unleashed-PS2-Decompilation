#include "common.h"
extern "C" f32 func_001EC4E0();
extern "C" void func_0068E300(void* p, f32 dt);
extern "C" void func_006906E0(void* p);
extern "C" void func_00690A30(void* p);
extern "C" void func_00690C40(void* p);
extern "C" void func_00691050(void* p);
extern "C" void func_00691140(void* p);
extern "C" void func_00691520(void* p);
extern "C" void func_006905C0(char* t, f32 dt) {
    *(f32*)(t + 0x94) += func_001EC4E0();
    func_0068E300(*(void**)(t + 0x60), dt);
    switch (*(u8*)(t + 0x20)) {
    case 0: func_006906E0(t); break;
    case 1: func_00690A30(t); break;
    case 2: func_00690C40(t); break;
    case 3: func_00691050(t); break;
    case 4: func_00691140(t); break;
    case 5: func_00691520(t); break;
    case 6: break;
    }
}
