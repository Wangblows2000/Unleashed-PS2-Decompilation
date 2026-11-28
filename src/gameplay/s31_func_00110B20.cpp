#include "common.h"
struct Sl { char pad[0x20]; int f20; };
extern "C" void func_001F34F0(Sl* s, int id);
extern "C" int func_001ECFA0(int a);
extern "C" void func_00225B30(void* p, int v);
extern int D_00872F48;
struct O110B20 { char pad[0x78]; Sl* slots[4]; };
extern "C" void func_00110B20(O110B20* o, int id) {
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        Sl* s = o->slots[i];
        if (s) {
            if (id == s->f20) {
                func_001F34F0(s, id);
                o->slots[i] = 0;
                break;
            }
        }
    }
    for (j = 0; j < 3; j++) {
        char* e = (char*)o + j * 56;
        if (id == *(int*)(e + 0x118)) {
            func_00225B30(e + 0xF0, func_001ECFA0(D_00872F48));
            break;
        }
    }
    if (*(int*)((char*)o + 0x988) == id) *(int*)((char*)o + 0x984) = 0;
}
