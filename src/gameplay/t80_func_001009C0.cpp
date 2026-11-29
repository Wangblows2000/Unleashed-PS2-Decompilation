#include "common.h"
class Item1009C0 { public: char pad[0x18]; virtual void v0(); virtual void v1(); virtual void init(const char* name, void* a, void* b); };
class UnkVirt_001009C0 { public: u32 cap; u32 n; Item1009C0** data; virtual void v0(); virtual Item1009C0* create(); };
extern "C" s32 func_00100740(Item1009C0* it, const char* name);
extern "C" void func_000D71D0(UnkVirt_001009C0* v, Item1009C0** pos, s32 cnt, Item1009C0** val);
extern "C" s32 func_001009C0(UnkVirt_001009C0* s, const char* name, void* a, void* b) {
    if (name == 0 || name[0] == 0 || a == 0) return -1;
    for (u32 i = 0; i < s->n; i++) {
        if (func_00100740(s->data[i], name) == 0) return i;
    }
    Item1009C0* p = s->create();
    if (p) {
        p->init(name, a, b);
        func_000D71D0(s, s->data + s->n, 1, &p);
        return s->n - 1;
    }
    return -1;
}
