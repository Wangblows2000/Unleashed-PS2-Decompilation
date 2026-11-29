#include "common.h"
extern "C" f32 func_001EC4E0();
extern "C" void func_0068E300(void* p, f32 dt);
extern "C" void func_0068F3F0(void* p);
extern "C" void func_0068F730(void* p);
extern "C" void func_0068F940(void* p);
extern "C" void func_0068FD50(void* p);
extern "C" void func_00690170(void* p);
extern "C" void func_0068F2E0(char* t, f32 dt) {
    *(f32*)(t + 0x94) += func_001EC4E0();
    func_0068E300(*(void**)(t + 0x60), dt);
    switch (*(u8*)(t + 0x20)) {
    case 0: func_0068F3F0(t); break;
    case 1: func_0068F730(t); break;
    case 2: func_0068F940(t); break;
    case 3: func_0068FD50(t); break;
    case 4: func_00690170(t); break;
    case 5: break;
    }
}
