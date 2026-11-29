#include "common.h"
extern "C" void func_000DCC90(void* a, const void* s);
extern "C" char D_007FBB40[];
extern "C" char D_007FBB48[];
extern "C" char D_007FBB50[];
extern "C" char D_007FBB58[];
extern "C" char D_007FBB60[];
extern "C" char D_007FBB68[];
extern "C" char D_007FBB70[];
extern "C" void func_004562B0(void* a, char* self) {
    switch (*(unsigned*)(self + 0x174)) {
    case 0: func_000DCC90(a, D_007FBB40); break;
    case 1: func_000DCC90(a, D_007FBB48); break;
    case 2: func_000DCC90(a, D_007FBB50); break;
    case 4: func_000DCC90(a, D_007FBB58); break;
    case 5: func_000DCC90(a, D_007FBB60); break;
    case 3: case 6: func_000DCC90(a, D_007FBB68); break;
    default: func_000DCC90(a, D_007FBB70); break;
    }
}
