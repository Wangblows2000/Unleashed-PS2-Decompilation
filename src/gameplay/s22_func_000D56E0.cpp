#include "common.h"
struct Own;
struct Nd { Nd* f0; Nd* f4; Nd* f8; Nd* fC; u8 b : 1; u8 pad10 : 7; char pad[0xB]; Own* f1C; };
struct Own { char pad[0xC]; int cnt; int pad2; Nd* head; };
extern "C" void func_000D5900(Own*, Nd*, Nd*);
extern "C" int func_000D56E0(char* a0) {
    Nd* n = (Nd*)(a0 - 0x20);
    Own* o = n->f1C;
    n->b = 0;
    n->f8 = 0;
    n->fC = o->head;
    if (o->head) o->head->f8 = n;
    o->head = n;
    if (n->f4 && !n->f4->b) func_000D5900(o, n, n->f4);
    if (n->f0 && !n->f0->b) func_000D5900(o, n->f0, n);
    o->cnt--;
    return 1;
}
