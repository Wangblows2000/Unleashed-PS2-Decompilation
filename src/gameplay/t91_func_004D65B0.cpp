#include "common.h"
struct Tag { Tag() {} };
struct Str {
    u8 f : 1;
    u8 sz : 7;
    u8 p1[3];
    u32 size;
    char* data;
    u32 len() const { return (*(u32*)this & 1) ? size : sz; }
};
struct Ent { char pad[8]; const char* name; };
struct Tbl { char pad[0x1C]; s32 n; };
struct Obj {
    char pad0[0xAC];
    Tbl* tbl;
    char pB0[0x1F0 - 0xB0];
    char p1F0[0x450 - 0x1F0];
    s32 mode;
    char pad454[0x460 - 0x454];
    s32* ids;
    char pad464[4];
    u8 on;
    char pad469[0x550 - 0x469];
    Str name;
};
extern "C" char D_00804F38[];
extern "C" void BasicString_AssignCStr(Str* s, const char* c);
extern "C" Str* BasicString_ReplaceRange(Str* s, u32 pos, u32 n, const char* first, const char* last, Tag t);
extern "C" Ent* func_000FD9C0(Tbl* t, s32 i);
extern "C" void func_0039C9E0(void* p, s32 id, u8 a, u8 b, f32 t);
extern "C" void func_000DBA30(void* p, s32 id, u8 a, u8 b, f32 t);
extern "C" bool func_004D65B0(Obj* s, s32 id, s32 a, s32 b, f32 t) {
    if (!s->on) return false;
    if (s->mode == 0) return false;
    BasicString_AssignCStr(&s->name, D_00804F38);
    Tbl* tb = s->tbl;
    s32 n = tb->n;
    for (s32 i = 0; i < n; i++) {
        if (id == s->ids[i]) {
            Tag tg;
            BasicString_AssignCStr(&s->name, func_000FD9C0(tb, i)->name);
            BasicString_ReplaceRange(&s->name, s->name.len() - 4, (u32)-1, 0, 0, tg);
            break;
        }
    }
    if (s->mode == 2) {
        func_0039C9E0(s->p1F0, id, a, b, t);
    } else {
        func_000DBA30(s->pB0, id, a, b, t);
    }
    return true;
}
