#include "common.h"
class UnkVirt_000E53B0 { public: char pad[0x1C]; virtual ~UnkVirt_000E53B0() {} };
struct Node { char pad[0x14]; UnkVirt_000E53B0* next; };
extern "C" int D_007545D0[3];
extern "C" void func_000E53B0(char* self) {
    Node* n = *(Node**)(self + 0x5C);
    while (n->next) {
        delete n->next;
    }
    n = *(Node**)(self + 0x60);
    while (n->next) {
        delete n->next;
    }
    for (int i = 0; i < 3; i++) {
        *(int*)(self + D_007545D0[i] * 4 + 0x28) = 0;
    }
}
