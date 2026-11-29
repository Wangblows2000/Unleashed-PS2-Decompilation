#include "common.h"
typedef int (*ReadFn)(void* h, void* buf, int n);
struct Pk { char pad[0x14]; int n; };
struct ObjFC { int type; Pk* p; };
extern "C" char D_007ABC30[], D_007ABCE0[];
extern "C" void func_00135B70(void* err, char* fmt, ...);
extern "C" int func_0014E080(ObjFC* o);
static inline bool rd(void* err, ReadFn fn, void* h, void* buf, int n) {
    if (fn(h, buf, n) != n) {
        func_00135B70(err, D_007ABC30);
        return false;
    }
    return true;
}
extern "C" bool func_0013FC80(void* err, void* h, ReadFn fn, ObjFC* o) {
    if (!rd(err, fn, h, o, 4)) return false;
    switch (o->type) {
    case 0x8000010:
        if (!rd(err, fn, h, (char*)o->p + 0x14, 4)) return false;
        {
            int n = o->p->n;
            if (!rd(err, fn, h, (char*)o->p + 0x1C, n)) return false;
        }
        break;
    case 0x5000002:
        if (!rd(err, fn, h, (char*)o + 4, 4)) return false;
        break;
    case 0x5000004:
        if (!rd(err, fn, h, (char*)o + 4, 4)) return false;
        break;
    case 0x1000001:
        break;
    default:
        func_00135B70(err, D_007ABCE0, func_0014E080(o));
        return false;
    }
    return true;
}
