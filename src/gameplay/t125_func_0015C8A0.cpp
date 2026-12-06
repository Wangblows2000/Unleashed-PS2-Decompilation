#include "common.h"
extern "C" char D_007ACE00[];
extern "C" char D_007ACE20[];
extern "C" char D_007ACE68[];
class UnkVirt_0015C8A0 {
public:
    virtual void v0();
    virtual void write(void* p, s32 n);
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual s32 ok();
};
extern "C" s32 sq_getinstanceup(void* L, s32 i, UnkVirt_0015C8A0** out, u32 tag);
extern "C" s32 sq_throwerror(void* L, const char* s);
extern "C" void sq_getinteger(void* L, s32 i, s32* out);
extern "C" void func_001191F0(void* L, s32 i, f32* out);
extern "C" double func_00688688(f32 f);
extern "C" s32 _stream_writen(void* L) {
    UnkVirt_0015C8A0* s = 0;
    if (sq_getinstanceup(L, 1, &s, 0x80000000) < 0) return sq_throwerror(L, D_007ACE00);
    if (!s->ok()) return sq_throwerror(L, D_007ACE20);
    s32 type;
    sq_getinteger(L, 3, &type);
    s32 v;
    f32 fv;
    switch (type) {
    case 'l': {
        sq_getinteger(L, 2, &v);
        s32 x = v;
        s->write(&x, 4);
        break;
    }
    case 'i': {
        sq_getinteger(L, 2, &v);
        s32 x = v;
        s->write(&x, 4);
        break;
    }
    case 's': {
        sq_getinteger(L, 2, &v);
        s16 x = v;
        s->write(&x, 2);
        break;
    }
    case 'w': {
        sq_getinteger(L, 2, &v);
        u16 x = v;
        s->write(&x, 2);
        break;
    }
    case 'c': {
        sq_getinteger(L, 2, &v);
        s8 x = v;
        s->write(&x, 1);
        break;
    }
    case 'b': {
        sq_getinteger(L, 2, &v);
        u8 x = v;
        s->write(&x, 1);
        break;
    }
    case 'f': {
        func_001191F0(L, 2, &fv);
        f32 x = fv;
        s->write(&x, 4);
        break;
    }
    case 'd': {
        func_001191F0(L, 2, &fv);
        double x = func_00688688(fv);
        s->write(&x, 8);
        break;
    }
    default:
        return sq_throwerror(L, D_007ACE68);
    }
    return 0;
}
/* _stream_writen was func_0015C8A0 (address 0x0015C8A0); evidence: analysis/naming/names.csv */
