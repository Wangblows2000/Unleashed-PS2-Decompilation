// near miss: 29/59, u16 id masked once at entry instead of twice
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0(void*, s32);
extern "C" void func_000D0320(void* m, s32 a, s32 b);
extern void* D_00872C08;
extern s8 D_00872C04;
extern u8 D_00874500[];
extern u8 D_0087F898[];

static inline void* inst() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            __register_global_object(D_00874500, (void*)func_000D02D0, D_0087F898);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    return D_00872C08;
}

struct Ent { u16 id; char pad[58]; };
struct Tbl { char pad[0xC]; Ent* e; u32 n; };
struct Obj {
    char pad[0xC4];
    s32 fC4;
    s32 fC8;
    char padCC[4];
    Tbl* tbl;
    void setId(u16 v) { fC8 = v; }
    Ent* find(u16 id) {
        Tbl* t = tbl;
        for (u32 i = 0; i < t->n; i++) {
            if (t->e[i].id == id) return &(*(Tbl* volatile*)&tbl)->e[i];
        }
        return 0;
    }
};

extern "C" s32 func_0010D8D0(Obj* o, u32 id)
{
    if (!o->find(id)) return 0;
    o->setId(id);
    func_000D0320(inst(), 0x1F, 4);
    o->fC4 = 1;
    return 1;
}
