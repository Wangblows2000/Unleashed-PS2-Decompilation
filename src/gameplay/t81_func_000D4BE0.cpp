#include "common.h"
struct Ent {
    s32 used; s32 u4; s32 w8; s32 uC; s32 u10; u8 b14; u8 p15[3]; s32 u18; char m1C[0x9C - 0x1C];
    s32 u9C; s32 uA0; s32 uA4; Ent* next;
};
struct Pool { u8 pad[0x20]; Ent* head; Ent* tail; Ent* arr; u32 cap; u32 cnt; };
extern "C" s32 func_000D64C0();
extern "C" void func_006819D8(char* d, const char* s);
static inline u32 FindFree(Pool* p) {
    if (p->cnt < p->cap) {
        for (u32 i = 0; i < p->cap; i++) {
            if (p->arr[i].used == 0) return i;
        }
    }
    return -1;
}
static inline void Append(Pool* p, Ent* e) {
    if (e) {
        if (p->head == 0) {
            p->head = e;
            p->tail = e;
        } else {
            p->tail->next = e;
            p->tail = e;
        }
    }
}
extern "C" u32 func_000D4BE0(Pool* p, const char* name, s32 a, s32 b) {
    u32 i = FindFree(p);
    Ent* e = &p->arr[i];
    e->used = 1;
    e->u4 = 0;
    e->w8 = b;
    e->u10 = 0;
    e->b14 = 1;
    e->u9C = a;
    e->uA0 = func_000D64C0();
    e->uA4 = 0;
    e->next = 0;
    p->cnt++;
    e->u18 = -1;
    func_006819D8(e->m1C, name);
    Append(p, e);
    return i;
}
