#include "common.h"
class UnkVirt_000E5460 { public: char pad[0x1C]; virtual ~UnkVirt_000E5460() {} };
struct Node { char pad[0x14]; UnkVirt_000E5460* next; };
extern "C" int D_007545D0[3];
extern "C" int D_00754540[];
extern "C" void* func_000D6BD0(int n);
extern "C" void* TObject_Construct(void* p, void* q);
extern "C" void func_000E5550(void* p);
extern "C" void func_000E5460(char* self) {
    Node* n = *(Node**)(self + 0x60);
    while (n->next) {
        delete n->next;
    }
    for (int i = 0; i < 3; i++) {
        int k = D_007545D0[i];
        void* p = func_000D6BD0(0x20);
        if (p) p = TObject_Construct(p, *(void**)(self + 0x60));
        void** slot = (void**)(self + k * 4 + 0x28);
        *slot = p;
        func_000E5550(p);
        **(int**)slot = D_00754540[k];
    }
}
