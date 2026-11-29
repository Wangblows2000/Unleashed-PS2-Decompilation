#include "common.h"
struct O {
    char pad0[0x210];
    u8 idx;
    void func_00480170();
    void func_00480210();
    void func_00480500();
};
typedef void (O::*PM)();
extern "C" void func_004805E0(O*, f32);
extern "C" void func_001FA490(char*, char*);
extern "C" void func_003D7DB0(char*, int, char*, char*);
extern "C" void* func_001090D0(O*, int);
extern "C" void func_002152F0(void*, char*);
extern "C" void* func_00109540(O*, int);
extern "C" void func_001FE260(void*, char*);
extern "C" void func_00480030(O* o) {
    char* s = (char*)o;
    if (o->idx < 3) {
        PM tab[3] = { &O::func_00480170, &O::func_00480210, &O::func_00480500 };
        (o->*tab[o->idx])();
    }
    func_004805E0(o, 2.0f);
    func_001FA490(s + 0x260, s + 0x220);
    func_003D7DB0(s + 0x1A0, *(int*)(s + 0x214), s + 0x220, s + 0xC0);
    func_002152F0(func_001090D0(o, 0), s + 0x220);
    func_001FE260(func_00109540(o, 0), s + 0x220);
}
