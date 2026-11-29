#include "common.h"
struct G7B0 { int a; int pad4; int pad8; int c; int pad10; int e; };
extern "C" G7B0 D_0087F7B0;
extern "C" int func_0010D330(G7B0* g);
extern "C" void func_001EDDE0(void* self, int id);
extern "C" void func_001EDBF0(void* self) {
    int a = D_0087F7B0.a;
    int c = D_0087F7B0.c;
    if (func_0010D330(&D_0087F7B0) || D_0087F7B0.e) {
        if (a == 0x36 && c == 2) {
            func_001EDDE0(self, 0x14);
            func_001EDDE0(self, 0x24);
        } else if (a == 0x3C && c == 1) {
            func_001EDDE0(self, 0x78);
            func_001EDDE0(self, 0x79);
            func_001EDDE0(self, 0x7A);
        } else if (a == 0x42 && c == 0) {
            func_001EDDE0(self, 0x2A);
        } else if (a == 0x48 && c == 3) {
            func_001EDDE0(self, 0x12E);
            func_001EDDE0(self, 0x197);
        } else if (a == 0x4E && c == 3) {
            func_001EDDE0(self, 0x33);
        } else if (a == 0x54 && c == 1) {
            func_001EDDE0(self, 0x4D);
            func_001EDDE0(self, 0x50);
        } else if (a == 0x54 && c == 2) {
            func_001EDDE0(self, 0x1E);
        } else if (a == 0x53) {
            func_001EDDE0(self, 0x19);
        }
    }
}
