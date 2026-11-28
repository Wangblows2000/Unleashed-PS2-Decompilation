#include "common.h"
struct Sl { char pad[0x20]; int f20; char pad2[0x830 - 0x24]; int f830; };
extern "C" void func_001F34F0(Sl* s, int id);
extern "C" void* func_001F35B0(Sl* s, int k);
extern "C" void func_00112D70(void* p);
extern "C" void func_00115920(void* p);
extern char* D_00872CE8;
struct O110BF0 { char pad[0x88]; Sl* slots[3]; };
extern "C" void func_00110BF0(O110BF0* o, int id) {
    int i;
    int j;
    int k;
    for (i = 0; i < 3; i++) {
        Sl* s = o->slots[i];
        if (s) {
            if (id == s->f20) {
                func_001F34F0(s, id);
                o->slots[i] = 0;
                break;
            }
        }
    }
    if (*(int*)((char*)o + 0x99C) == id) *(int*)((char*)o + 0x998) = 0;
    func_00115920(D_00872CE8 + 0x5B0);
    for (j = 0; j < 3; j++) {
        Sl* s = o->slots[j];
        if (s) {
            int n = s->f830;
            for (k = 0; k < n; k++) {
                func_00112D70(func_001F35B0(o->slots[j], k));
            }
        }
    }
}
