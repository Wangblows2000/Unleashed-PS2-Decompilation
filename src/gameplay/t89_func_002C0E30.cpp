#include "common.h"
struct Ent { s32 type; char f4[0x24]; s32 f28; };
extern Ent D_00762310[];
extern "C" s32 func_002C0B10(void*);
extern "C" void* func_002C0890(void*, s32);
extern "C" void* func_002C0860(void*, s32);
extern "C" void func_002C4230(void*, s32);
extern "C" void func_002C38C0(void*, char*);
extern "C" void func_002C0E30(void* o, s32 id) {
    if (id != -1 && id <= 0x50 && func_002C0B10(o)) {
        void* r = 0;
        switch (D_00762310[id].type) {
        case 0: r = func_002C0890(o, 0); break;
        case 1: r = func_002C0890(o, 1); break;
        case 2: r = func_002C0890(o, -1); break;
        case 3: r = func_002C0860(o, 0); break;
        case 4: r = func_002C0890(o, -1); break;
        }
        if (r) {
            func_002C4230(r, D_00762310[id].f28);
            func_002C38C0(r, D_00762310[id].f4);
        }
    }
}
