#include "common.h"
struct Vec_002D2AF0;
struct It_002D2AF0 {
    Vec_002D2AF0* c;
    s32 i;
    It_002D2AF0(Vec_002D2AF0* c_, s32 i_) : c(c_), i(i_) {}
    It_002D2AF0 operator+(s32 n) const { It_002D2AF0 t = *this; t.i += n; return t; }
};
struct Vec_002D2AF0 {
    void* p0;
    u32 size;
    It_002D2AF0 begin() { return It_002D2AF0(this, 0); }
    It_002D2AF0 end() { return It_002D2AF0(this, *(volatile u32*)&size); }
};
extern "C" It_002D2AF0 func_002D37F0(Vec_002D2AF0* v, It_002D2AF0 first, It_002D2AF0 last);
extern "C" void VectorBool_InsertFill(Vec_002D2AF0* v, It_002D2AF0 pos, u32 n, const u8* val);
extern "C" void func_002D2AF0(Vec_002D2AF0* v, u32 n, u8 val) {
    u32 sz = v->size;
    if (sz < n) {
        VectorBool_InsertFill(v, v->end(), n - sz, &val);
    } else if (n < sz) {
        func_002D37F0(v, v->begin() + n, v->end());
    }
}
