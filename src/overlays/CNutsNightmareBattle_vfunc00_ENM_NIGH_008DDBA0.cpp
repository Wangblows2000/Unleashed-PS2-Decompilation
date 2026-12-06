#include "common.h"
struct E { f32 a; s32 b, c, d; };
struct E1 {
    s16 h0;
    s16 h2;
    u8 pad4[0xE];
    s16 h12;
    u8 pad14[0xC];
    f32 f20;
    f32 f24;
    f32 f28;
    u8 pad2C[4];
    f32 f30;
    u8 pad34[0xC];
};
struct S_008DDBA0 {
    u8 pad0[0xC];
    s32 unkC;
    E1* arr;
    s32 n;
    E* ent[2];
    s32 cnt[2];
    s32* ang;
    s32 nang;
};
class CD_SquirrelObject { public: CD_SquirrelObject(const CD_SquirrelObject&); ~CD_SquirrelObject(); char pad[0xC]; };
extern "C" {
extern char D_00974208[];
extern char D_00974210[];
extern char D_00974220[];
extern char D_00974228[];
extern char D_00974230[];
extern char D_00974240[];
extern char D_00974250[];
extern char D_00974258[];
extern char D_00974260[];
extern char D_00974268[];
extern char D_00974270[];
extern char D_00974280[];
extern char D_00974288[];
extern char D_00974298[];
extern char D_009742A0[];
extern char D_009742A8[];
extern char D_009742B0[];
void func_008DDAF0(void* self);
s32 ScriptTable_GetBoolOrDefault(void* self, void* src, const char* key, s32 def);
void* Heap_Alloc(u32 n, s32 a, s32 b, s32 c);
void func_0067ECC8(void* p, s32 v, u32 n);
void func_00681230(char* buf, const char* fmt, s32 n);
s32 func_001F5230(void* src, const char* key);
CD_SquirrelObject func_001F5340(void* src, const char* key);
s32 SqObject_GetSize(const CD_SquirrelObject& t);
f32 func_002A37F0(void* self, void* src, const char* key, s32 i, const char* name, f32 def);
f32 ScriptTable_GetNestedFloat(void* self, void* src, const char* key, s32 i, const char* name, const char* name2, f32 def);
s32 func_002A46F0(void* self, void* src, const char* key, s32 i, const char* name, s32 def);
}
extern "C" void CNutsNightmareBattle_vfunc00_ENM_NIGH(S_008DDBA0* self, void* src) {
    s32 i;
    s32 k;
    s32 j;
    func_008DDAF0(self);
    self->unkC = ScriptTable_GetBoolOrDefault(self, src, D_00974208, 0);
    if (func_001F5230(src, D_00974210)) {
        self->n = SqObject_GetSize(func_001F5340(src, D_00974210));
        u32 n = self->n << 6;
        self->arr = (E1*)Heap_Alloc(n, 0, 0, 0);
        func_0067ECC8(self->arr, 0, n);
        for (i = 0; i < self->n; i++) {
            self->arr[i].h0 = func_002A46F0(self, src, D_00974210, i, D_00974220, 0);
            self->arr[i].h2 = func_002A46F0(self, src, D_00974210, i, D_00974228, 0);
            self->arr[i].h12 = func_002A46F0(self, src, D_00974210, i, D_00974230, 0);
            self->arr[i].f30 = func_002A37F0(self, src, D_00974210, i, D_00974240, 10.0f);
            self->arr[i].f20 = ScriptTable_GetNestedFloat(self, src, D_00974210, i, D_00974250, D_00974258, 0.0f);
            self->arr[i].f24 = ScriptTable_GetNestedFloat(self, src, D_00974210, i, D_00974250, D_00974260, 0.0f);
            self->arr[i].f28 = ScriptTable_GetNestedFloat(self, src, D_00974210, i, D_00974250, D_00974268, 1.0f);
        }
    }
    if (func_001F5230(src, D_00974270)) {
        self->nang = SqObject_GetSize(func_001F5340(src, D_00974270));
        u32 n = self->nang << 2;
        self->ang = (s32*)Heap_Alloc(n, 0, 0, 0);
        func_0067ECC8(self->ang, 0, n);
        for (i = 0; i < self->nang; i++) {
            self->ang[i] = (s32)(32768.0f * (func_002A37F0(self, src, D_00974270, i, D_00974280, 30.0f) / 180.0f));
        }
    }
    for (j = 0; j < 2; j++) {
        char buf[16];
        func_00681230(buf, D_00974288, j + 1);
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
