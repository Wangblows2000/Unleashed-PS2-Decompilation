#include "common.h"
struct Ent { s32 a; char* name; };
struct Tbl { s32 pad0; s32 n; Ent* e; };
extern "C" {
extern char D_00972CF8[];
extern char D_00972BF8[];
extern char D_00972C58[];
s32 func_00681DD8(const char* a, const char* b, s32 n);
s32 func_008D57F0(const char* nm, void* dst, s32 a, s32 b);
void func_00539630(void* p, void* dtor);
void* func_000D6BE0(u32 n);
void* func_00539830(void* p, void* ctor, void* dtor, s32 sz, s32 n);
void func_008D50D0(void* p);
void CSfxNodeInfoNightmare_Destruct_ENM_NIGH(void* p, s32 f);
void func_008D5980(void* p, f32 x, f32 y, f32 z);
u8* func_008D4A50(u8* self, s32 i);
}
extern "C" s32 func_008D4480(u8* self) {
    u8* a = *(u8**)(self + 0x594);
    if (!a) return 0;
    Tbl* t = *(Tbl**)(a + 0xC);
    if (!t) return 0;
    u8* e = (u8*)t->e;
    char* nm;
    s32 n = 0;
    n += 4;
    for (s32 i = 0; i < t->n; i++, e += 8) {
        nm = *(char**)(e + 4);
        if (!func_00681DD8(nm, D_00972CF8, 4)) {
            n += func_008D57F0(nm, 0, 0, 0);
        } else if (!func_00681DD8(nm, D_00972BF8, 9)) {
            n += func_008D57F0(nm, 0, 0, 0);
        }
    }
    if (n <= 0) return 0;
    if (*(void**)(self + 0xA80)) {
        func_00539630(*(void**)(self + 0xA80), (void*)CSfxNodeInfoNightmare_Destruct_ENM_NIGH);
        *(void**)(self + 0xA80) = 0;
    }
    void* p = func_00539830(func_000D6BE0((n << 7) + 0x10), (void*)func_008D50D0, (void*)CSfxNodeInfoNightmare_Destruct_ENM_NIGH, 0x80, n);
    *(void**)(self + 0xA80) = p;
    if (!p) return 0;
    *(s32*)(self + 0xA84) = n;
    u8* d = *(u8**)(self + 0xA80);
    u8* e2 = (u8*)t->e;
    for (s32 j = 0; j < t->n; j++, e2 += 8) {
        char* nm2 = *(char**)(e2 + 4);
        if (!func_00681DD8(nm2, D_00972CF8, 4)) {
            d += func_008D57F0(nm2, d, *(s32*)e2, 0) << 7;
        } else if (!func_00681DD8(nm2, D_00972BF8, 9)) {
            d += func_008D57F0(nm2, d, *(s32*)e2, 0) << 7;
        } else if (!func_00681DD8(nm2, D_00972C58, 6)) {
            func_008D5980(d, -0.24199999868869781f, 0.026099998503923416f, -0.08859999477863312f);
            d += func_008D57F0(nm2, d, *(s32*)e2, 0) << 7;
            func_008D5980(d, 0.24199999868869781f, 0.026099998503923416f, -0.08859999477863312f);
            d += func_008D57F0(nm2, d, *(s32*)e2, 0) << 7;
            func_008D5980(d, 0.0f, -0.035499997437000275f, -0.1428999900817871f);
            d += func_008D57F0(nm2, d, *(s32*)e2, 0) << 7;
        } else if (!func_00681DD8(nm2, D_00972CF8, 4)) {
            func_008D5980(d, -0.01899999938905239f, -0.13009999692440033f, -0.11419999599456787f);
            d += func_008D57F0(nm2, d, *(s32*)e2, 0) << 7;
        }
    }
    u8* q = func_008D4A50(self, 2);
    if (q) *(s32*)(q + 0x70) = 0;
    q = func_008D4A50(self, 3);
    if (q) *(s32*)(q + 0x70) = 0;
    return *(s32*)(self + 0xA84);
}
