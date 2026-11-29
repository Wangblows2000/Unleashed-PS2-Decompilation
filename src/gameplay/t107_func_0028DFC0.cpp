#include "common.h"
struct Obj;
struct Group;
struct Item { char pad[0x84]; Group* g; char pad2[0x144 - 0x88]; };
struct Group { s32 n; Item* items; s32 x8; Obj* owner; };
struct SrcG { s32 n; char pad[12]; };
struct Src { char pad[0x24]; s32 count; SrcG* g; };
struct Obj {
    s32 count; Group* groups; f32 a, b, c, d;
    char pad18[0x38 - 0x18];
    s32 x38, x3c; char pad40[4]; void* x44;
    Group storage[1];
};
extern "C" char D_007CB890[];
extern "C" void* func_0028DEF0(s32 size, const char* file, s32 line);
extern "C" void func_00288FD0(Item* it);
extern "C" s32 func_0028EE70(Obj* o, Src* s);
extern "C" void func_0028F160(void* p, s32 n);
extern "C" void func_0028E190(Obj* o, Src* s, void* a);
extern "C" void func_0028F170(void);
extern "C" void func_0028DFC0(Obj* o, Src* src, void* arg) {
    s32 total = 0;
    s32 i;
    o->count = src->count;
    o->groups = o->storage;
    for (i = 0; i < o->count; i++) {
        o->groups[i].n = src->g[i].n;
        o->groups[i].items = (Item*)((char*)o + o->count * 16 + total * 0x144 + 0x48);
        for (s32 j = 0; j < o->groups[i].n; j++) {
            func_00288FD0(&o->groups[i].items[j]);
            o->groups[i].items[j].g = &o->groups[i];
        }
        total += src->g[i].n;
        o->groups[i].x8 = 0;
        o->groups[i].owner = o;
    }
    o->a = 0.0f;
    o->b = -1.0f;
    o->c = 1.0f;
    o->d = 0.0f;
    o->x38 = 0;
    o->x3c = 0;
    o->x44 = 0;
    s32 n = func_0028EE70(o, src);
    if (n > 0) o->x44 = func_0028DEF0(n * 0x18, D_007CB890, 0xE9);
    func_0028F160(o->x44, n);
    func_0028E190(o, src, arg);
    func_0028F170();
}
