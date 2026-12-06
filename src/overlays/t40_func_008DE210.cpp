#include "common.h"
struct E { f32 a; s32 b, c, d; };
struct S_008DE210 {
    u8 pad0[0xC];
    E* ent[8];
    s32 cnt[8];
};
class CD_SquirrelObject { public: CD_SquirrelObject(const CD_SquirrelObject&); ~CD_SquirrelObject(); char pad[0xC]; };
extern "C" {
extern char D_009742B8[];
extern char D_00974298[];
extern char D_009742A0[];
extern char D_009742A8[];
extern char D_009742B0[];
void func_000D6700(void* p);
void* Heap_Alloc(u32 n, s32 a, s32 b, s32 c);
void func_0067ECC8(void* p, s32 v, u32 n);
void func_00681230(char* buf, const char* fmt, s32 n);
s32 func_001F5230(void* src, const char* key);
CD_SquirrelObject func_001F5340(void* src, const char* key);
s32 SqObject_GetSize(const CD_SquirrelObject& t);
f32 func_002A37F0(void* self, void* src, const char* key, s32 i, const char* name, f32 def);
s32 func_002A46F0(void* self, void* src, const char* key, s32 i, const char* name, s32 def);
}
extern "C" void CNutsNightmareMotion_vfunc00_ENM_NIGH(S_008DE210* self, void* src) {
    s32 k;
    s32 i;
    s32 j;
    for (i = 0; i < 8; i++) {
        if (self->ent[i]) {
            func_000D6700(self->ent[i]);
            self->ent[i] = 0;
        }
        self->cnt[i] = 0;
    }
    for (j = 0; j < 8; j++) {
        char buf[16];
        func_00681230(buf, D_009742B8, j);
        if (func_001F5230(src, buf)) {
            self->cnt[j] = SqObject_GetSize(func_001F5340(src, buf));
            u32 n = (self->cnt[j] + 1) << 4;
            self->ent[j] = (E*)Heap_Alloc(n, 0, 0, 0);
            func_0067ECC8(self->ent[j], 0, n);
            for (k = 0; k < self->cnt[j]; k++) {
                self->ent[j][k].a = func_002A37F0(self, src, buf, k, D_00974298, 0.1f);
                self->ent[j][k].b = func_002A46F0(self, src, buf, k, D_009742A0, 0);
                self->ent[j][k].c = func_002A46F0(self, src, buf, k, D_009742A8, 0);
                self->ent[j][k].d = func_002A46F0(self, src, buf, k, D_009742B0, 0);
            }
            self->ent[j][k].a = -1.0f;
            self->ent[j][k].b = 0;
            self->ent[j][k].c = 0;
            self->ent[j][k].d = 0;
        }
    }
}
