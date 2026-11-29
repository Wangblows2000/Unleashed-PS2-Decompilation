#include "common.h"
extern "C" char D_007CB6D0[];
extern "C" char D_007CB6E8[];
extern "C" void func_0027F610(const char* fmt, ...);
extern "C" void func_00681F90(char*, const char*, int);
extern "C" void func_006819D8(char*, const char*);
struct Ent { const char* s; int id; };
struct Tab { char pad[0x34]; int count; char pad38[4]; Ent* ents; };
struct Obj { char pad[0xC]; Tab* t; };
extern "C" void func_00286F00(Obj* o, int id, char* dst, int n) {
    Tab* t = o->t;
    bool ok = id < t->count;
    if (!ok) {
        func_0027F610(D_007CB6D0, ok);
        for (;;) { asm volatile("nop\n nop\n nop\n nop\n nop"); }
    }
    for (int i = 0; i < t->count; i++) {
        if (t->ents[i].id == id) { func_00681F90(dst, t->ents[i].s, n); return; }
    }
    func_006819D8(dst, D_007CB6E8);
}

