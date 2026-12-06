#include "common.h"
struct Str;
extern "C" void func_000DCC90(Str* s, const char* c);
extern "C" void func_000D2760(Str* s, s32 f);
struct Str {
    u32 w[3];
    Str(const char* c) { func_000DCC90(this, c); }
    ~Str() { func_000D2760(this, -1); }
};
struct Vec { s32 cap; s32 size; Str* data; };
struct S8 { s32 x, y; };
struct SqObj { s32 a; S8 b; SqObj(const SqObj&); };
struct Z { s8 v; };
extern "C" {
extern void* D_00872F70;
s32 SqObject_GetSize(SqObj* o);
void StdVectorString_Reserve(Vec* v, u32 n);
SqObj SquirrelObject_GetValueInt(SqObj* o, s32 i);
void sq_pushobject(void* v, S8 o);
const char* sq_getstring_Wrapper(Z k, void* v, s32 idx);
void func_00119B70(void* v);
void Vector_Insert(Vec* v, Str* pos, s32 n, const Str& s);
void SquirrelObject_Destruct(SqObj* o, s32 f);
s32 func_002B8D40(void* a, void* b, Vec* v, Z k);
void func_000D23E0(Vec* v, s32 f);
}
extern "C" s32 func_002BBD30(char* self, void* a, SqObj* o) {
    Vec v;
    v.cap = 0;
    v.size = 0;
    v.data = 0;
    StdVectorString_Reserve(&v, SqObject_GetSize(o));
    for (s32 i = 0; i < SqObject_GetSize(o); i++) {
        SqObj e = SquirrelObject_GetValueInt(o, i);
        sq_pushobject(D_00872F70, e.b);
        Z z = { 0 };
        const char* s = sq_getstring_Wrapper(z, D_00872F70, -1);
        func_00119B70(D_00872F70);
        Vector_Insert(&v, v.data + v.size, 1, Str(s));
        SquirrelObject_Destruct(&e, -1);
    }
    Z z2 = { 0 };
    s32 r = func_002B8D40(*(void**)(self + 0x4C), a, &v, z2);
    func_000D23E0(&v, 0);
    return r;
}
