#include "common.h"
struct S8 { s32 x, y; };
class CD_SquirrelObject { public: s32 a; S8 b; CD_SquirrelObject(const CD_SquirrelObject&); ~CD_SquirrelObject(); };
typedef CD_SquirrelObject P;
struct Z { s8 v; };
extern "C" {
extern void* D_00872F70;
void sq_pushobject(void* g, S8 b);
s32 sq_getinteger_Wrapper4(Z f, void* g, s32 n);
void func_00119B70(void* g);
s32 SqObject_GetSize(const P& a);
s32 func_001F5230(const P& a, const char* k);
P SquirrelObject_GetValueInt(const P& a, s32 i);
P func_001F5340(const P& a, const char* k);
}
static inline s32 get_val(const P& t) {
    sq_pushobject(D_00872F70, t.b);
    s32 v = sq_getinteger_Wrapper4(Z(), D_00872F70, -1);
    func_00119B70(D_00872F70);
    return v;
}
extern "C" s32 func_002A50D0(void* self, const P& src, const char* k1, s32 idx, const char* k2, s32 idx2, s32 def) {
    if (func_001F5230(src, k1)) {
        s32 r;
        {
            P t = func_001F5340(src, k1);
            r = idx < SqObject_GetSize(t);
        }
        if (r) {
            {
                P t1 = func_001F5340(src, k1);
                P t2 = SquirrelObject_GetValueInt(t1, idx);
                r = func_001F5230(t2, k2);
            }
            if (r) {
                {
                    P t1 = func_001F5340(src, k1);
                    P t2 = SquirrelObject_GetValueInt(t1, idx);
                    P t3 = func_001F5340(t2, k2);
                    r = idx2 < SqObject_GetSize(t3);
                }
                if (r) {
                    P t1 = func_001F5340(src, k1);
                    P t2 = SquirrelObject_GetValueInt(t1, idx);
                    P t3 = func_001F5340(t2, k2);
                    P t4 = SquirrelObject_GetValueInt(t3, idx2);
                    return get_val(t4);
                }
            }
        }
    }
    return def;
}
