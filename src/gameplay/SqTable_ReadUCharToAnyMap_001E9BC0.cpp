#include "common.h"
typedef s32 TP; typedef u8 TQ; typedef u8 TF; typedef bool TR; typedef u8 TS; typedef u8 TC;
struct S8 { s32 x, y; };
class CD_SquirrelObject { public: s32 a; S8 b; s32 pad; CD_SquirrelObject(const CD_SquirrelObject&); ~CD_SquirrelObject(); };
struct Z { s8 v; };
struct Str { u32 w0; u32 w4; char* p; const char* c_str() const { return (w0 & 1) ? p : (const char*)this + 1; } };
extern "C" void* func_000D6BD0(unsigned int n);
class boost_any_placeholder { public: virtual ~boost_any_placeholder(); static void* operator new(unsigned int n) { return func_000D6BD0(n); } };
class boost_any_holder_unsigned_char : public boost_any_placeholder { public: TF v; boost_any_holder_unsigned_char(TC x) : v(x) {} };
struct Slot { u32 key; boost_any_placeholder* p; };
extern "C" {
extern void* D_00872F70;
Slot* func_00193180(void* map, const u32* key);
Str* func_002E1810(s32 a, s32 b);
s32 func_002DDEC0(const void* o, const char* k);
CD_SquirrelObject func_001F5340(const void* o, const char* k);
void sq_pushobject(void* g, S8 b);
TR sq_getinteger_Wrapper2(Z f, void* g, s32 n);
void func_00119B70(void* g);
}
static inline void put(void* map, u32 key, TQ v) {
    boost_any_placeholder** s = &func_00193180(map, &key)->p;
    boost_any_placeholder* n = new boost_any_holder_unsigned_char(v);
    boost_any_placeholder* o = *s;
    *s = n;
    delete o;
}
static inline TS get_int(const CD_SquirrelObject& t) {
    sq_pushobject(D_00872F70, t.b);
    TR v = sq_getinteger_Wrapper2(Z(), D_00872F70, -1);
    func_00119B70(D_00872F70);
    return v;
}
extern "C" void SqTable_ReadUCharToAnyMap(void* src, void* map, TP v, u32 key, const Str* name, s32 a, s32 b) {
    u8 x = v; put(map, key, x);
    Str* s = func_002E1810(a, b);
    if (func_002DDEC0(src, s->c_str())) {
        CD_SquirrelObject t = func_001F5340(src, s->c_str());
        if (func_002DDEC0(&t, name->c_str())) {
            CD_SquirrelObject t2 = func_001F5340(&t, name->c_str());
            put(map, key, get_int(t2));
        }
    }
}
/* SqTable_ReadUCharToAnyMap was func_001E9BC0 (address 0x001E9BC0); evidence: analysis/naming/names.csv */
