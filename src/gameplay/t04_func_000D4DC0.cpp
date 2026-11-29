#include "common.h"
struct E { s32 used; s32 f4; s32 f8; s32 fC; s32 f10; s8 f14; char p15[3]; s32 f18; char f1C[0x80]; s32 f9C; s32 fA0; s32 fA4; E* next; };
struct S {
    char pad[0x20]; E* head; E* tail; E* pool; u32 cap; u32 count;
    s32 findFree() {
        if (count < cap) {
            for (u32 i = 0; i < cap; i++) {
                if (pool[i].used == 0) return i;
            }
        }
        return -1;
    }
    void append(E* e) {
        if (e) {
            if (head == 0) { head = e; tail = e; }
            else { tail->next = e; tail = e; }
        }
    }
};
extern "C" void func_006819D8(char*, const char*);
extern "C" s32 func_000D4DC0(S* s, const char* name, s32 b, s32 c, s32 d) {
    s32 idx = s->findFree();
    E* e = &s->pool[idx];
    e->used = 1;
    e->f4 = 0;
    e->f8 = d;
    e->f10 = b;
    e->f14 = 0;
    e->f9C = -1;
    e->fA0 = -1;
    e->fA4 = 0;
    e->next = 0;
    s->count++;
    e->f18 = -1;
    func_006819D8(e->f1C, name);
    s->append(e);
    return idx;
}
