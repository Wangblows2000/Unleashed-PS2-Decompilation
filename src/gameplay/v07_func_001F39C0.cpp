#include "common.h"
struct L { s32 n; void* s; };
struct Dsc { char p0[4]; u32 type; char p1[4]; void (*fn)(void*, void*); s16 size; s16 flags; };
extern "C" char D_00880331[];
extern "C" char D_007BFAF0[];
extern "C" char D_007BFB20[];
extern "C" char D_007BFB50[];
extern "C" void func_00681140(char*, int, char*, ...);
extern "C" void func_00680420(char*);
extern "C" void sq_getstring(void*, int, void*);
extern "C" void sq_getinteger(void*, int, void*);
extern "C" void func_001191F0(void*, int, void*);
extern "C" int func_00119270(void*, int, void*);
extern "C" int sq_getinstanceup(void*, int, void*, void*);
extern "C" void func_00116CB0(void*, int);
extern "C" void func_00116D90(void*, f32);
extern "C" void func_00116D20(void*, int);
extern "C" void sq_pushstring(void*, char*, int);
extern "C" int setVar(L* l, Dsc* d, char* out)
{
    if (d->flags & 3) {
        char* v = 0;
        if (l->n >= 2) sq_getstring(l->s, 2, &v);
        func_00681140(D_00880331, 0x102, D_007BFAF0, v);
    }
    switch (d->type) {
    case 0: {
        if (!out) break;
        s32 t = 0;
        if (l->n >= 3) sq_getinteger(l->s, 3, &t);
        s32 r = t;
        switch (d->size) {
        case 1: *(s8*)out = r; r = (s8)r; break;
        case 2: *(s16*)out = r; r = (s16)r; break;
        default: *(s32*)out = r; break;
        }
        func_00116CB0(l->s, r);
        return 1;
    }
    case 1: {
        if (!out) break;
        s32 t = 0;
        if (l->n >= 3) sq_getinteger(l->s, 3, &t);
        *(s32*)out = t;
        func_00116CB0(l->s, *(s32*)out);
        return 1;
    }
    case 2: {
        if (!out) break;
        f32 t = 0.0f;
        if (l->n >= 3) func_001191F0(l->s, 3, &t);
        *(f32*)out = t;
        func_00116D90(l->s, *(f32*)out);
        return 1;
    }
    case 3: {
        if (!out) break;
        s32 r;
        s32 t;
        if (l->n >= 3 && func_00119270(l->s, 3, &t) >= 0) r = t;
        else r = 0;
        *(u8*)out = r != 0;
        func_00116D20(l->s, *(u8*)out);
        return 1;
    }
    case 7: {
        void* t;
        void* r;
        if (sq_getinstanceup(l->s, 3, &t, (void*)d->fn) < 0) r = 0;
        else r = t;
        if (!r) func_00680420(D_007BFB20);
        d->fn(out, r);
        return 0;
    }
    case 6: {
        char* v = 0;
        if (l->n >= 2) sq_getstring(l->s, 2, &v);
        func_00681140(D_00880331, 0x102, D_007BFB50, v);
    }
    case 5: {
        if (!out) break;
        s8* t0 = 0;
        if (l->n >= 3) sq_getstring(l->s, 3, &t0);
        s8* t = t0;
        if (!t) break;
        u8 n = *(u8*)out;
        int i = 0;
        while (t[i]) {
            out[i + 1] = t[i];
            i++;
            if (i == n) break;
        }
        out[i + 1] = 0;
        sq_pushstring(l->s, out + 1, -1);
        return 1;
    }
    }
    return -1;
}
/* setVar was func_001F39C0 (address 0x001F39C0); evidence: analysis/naming/names.csv */
