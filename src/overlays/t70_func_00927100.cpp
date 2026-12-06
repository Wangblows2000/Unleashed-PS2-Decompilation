#include "common.h"
struct T70Y { s32 a, b; };
class CD_SquirrelObject { public: CD_SquirrelObject() {} ~CD_SquirrelObject(); s32 h; T70Y y; };
struct T70Z { s8 v; };
struct E3 { s32 flag; s32 type; f32 val; s16 h; };
struct E2 { E3* p; s32 n; };
struct S_00927100 {
    u8 pad0[0xC];
    E2* p0C;
    s32 n10;
    u8 pad14[0x20 - 0x14];
    f32 f20, f24, f28;
    u8 pad2C[4];
    f32 f30, f34, f38;
    u8 pad3C[4];
    f32 f40, f44, f48;
    u8 pad4C[4];
    f32 f50, f54, f58;
    u8 pad5C[4];
    s32 i60;
    s32* p64;
    s32 n68;
};
extern "C" {
extern void* D_00872F70;
extern char D_00944A90[];
extern char D_00944A98[];
extern char D_00944AA8[];
extern char D_00944AB8[];
extern char D_00944AC8[];
extern char D_00944AD0[];
extern char D_00944AD8[];
extern char D_00944AE0[];
extern char D_00944AF0[];
extern char D_00944B08[];
extern char D_00944B18[];
extern char D_00944B28[];
extern char D_00944B30[];
void func_00926F80(void* self, void* src);
s32 func_001F5230(void* src, const char* key);
CD_SquirrelObject func_001F5340(void* src, const char* key);
s32 SqObject_GetSize(const CD_SquirrelObject& t);
CD_SquirrelObject SquirrelObject_GetValueInt(const CD_SquirrelObject& t, s32 i);
void sq_pushobject(void* d, T70Y y);
s32 sq_getinteger_Wrapper4(T70Z c, void* d, s32 n);
void func_00119B70(void* d);
void* func_000D6BE0(int n);
void func_0067ECC8(void* p, s32 v, s32 n);
s32 ScriptTable_GetBoolOrDefault(void* self, void* src, const char* key, s32 def);
f32 ScriptTable_GetFloatAtKeyKey(void* self, const CD_SquirrelObject& t, const char* k1, const char* k2, f32 def);
s32 ScriptTable_GetInt(void* self, const CD_SquirrelObject& t, const char* key, s32 def);
}
static inline s32 get_int(const CD_SquirrelObject& t) {
    sq_pushobject(D_00872F70, t.y);
    s32 v = sq_getinteger_Wrapper4(T70Z(), D_00872F70, -1);
    func_00119B70(D_00872F70);
    return v;
}
extern "C" void EnmBigChaser_CBigChaserParam_vfunc00_ENM_DAY(S_00927100* self, void* src) {
    func_00926F80(self, src);
    if (func_001F5230(src, D_00944A90)) {
        self->n68 = SqObject_GetSize(func_001F5340(src, D_00944A90));
        self->p64 = (s32*)func_000D6BE0(self->n68 << 2);
        for (s32 i = 0; i < self->n68; i++) {
            self->p64[i] = get_int(SquirrelObject_GetValueInt(func_001F5340(src, D_00944A90), i));
        }
    }
    self->i60 = ScriptTable_GetBoolOrDefault(self, src, D_00944A98, 0);
    if (func_001F5230(src, D_00944AA8)) {
        CD_SquirrelObject t = func_001F5340(src, D_00944AA8);
        self->f20 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AB8, D_00944AC8, 0.0f);
        self->f24 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AB8, D_00944AD0, 1.0f);
        self->f28 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AB8, D_00944AD8, -14.0f);
        self->f30 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AE0, D_00944AC8, 0.0f);
        self->f34 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AE0, D_00944AD0, 0.0f);
        self->f38 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AE0, D_00944AD8, 0.0f);
    }
    if (func_001F5230(src, D_00944AF0)) {
        CD_SquirrelObject t = func_001F5340(src, D_00944AF0);
        self->f40 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AB8, D_00944AC8, 0.0f);
        self->f44 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AB8, D_00944AD0, 1.0f);
        self->f48 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AB8, D_00944AD8, -14.0f);
        self->f50 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AE0, D_00944AC8, 0.0f);
        self->f54 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AE0, D_00944AD0, 0.0f);
        self->f58 = ScriptTable_GetFloatAtKeyKey(self, t, D_00944AE0, D_00944AD8, 0.0f);
    }
    if (func_001F5230(src, D_00944B08)) {
        CD_SquirrelObject t = func_001F5340(src, D_00944B08);
        self->n10 = SqObject_GetSize(t);
        if (self->n10 > 0) {
            self->p0C = (E2*)func_000D6BE0(self->n10 << 3);
            func_0067ECC8(self->p0C, 0, self->n10 << 3);
            E2* e2 = self->p0C;
            for (s32 j = 0; j < self->n10; j++, e2++) {
                e2->n = SqObject_GetSize(SquirrelObject_GetValueInt(t, j));
                if (e2->n > 0) {
                    e2->p = (E3*)func_000D6BE0(e2->n << 4);
                    func_0067ECC8(e2->p, 0, e2->n << 4);
                    E3* e3 = e2->p;
                    for (s32 k = 0; k < e2->n; k++, e3++) {
                        CD_SquirrelObject c = SquirrelObject_GetValueInt(SquirrelObject_GetValueInt(t, j), k);
                        e3->type = ScriptTable_GetInt(self, c, D_00944B18, -1);
                        e3->val = (f32)ScriptTable_GetInt(self, c, D_00944B28, -1);
                        e3->h = ScriptTable_GetInt(self, c, D_00944B30, e3->type == 5 ? 0xB4 : 0);
                        if (e3->type >= 0 && e3->val >= 0.0f) e3->flag = 1;
                    }
                }
            }
        }
    }
}
