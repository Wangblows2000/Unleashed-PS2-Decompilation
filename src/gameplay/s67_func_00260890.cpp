#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct R { char b[0x40]; R& operator=(const R& o); };
struct O { char pad[0x10]; char* arr; char pad2[8]; s8* flags; };
struct P { char pad[0x30]; O* o; };
extern "C" void func_001FA490(void*, const void*);
inline R& R::operator=(const R& o) { func_001FA490(this, &o); return *this; }
extern "C" char* func_00545270(O*, int);
extern "C" R func_001FA1B0(V4*);
extern "C" void func_001F9D70(void*, C_0084A2C0*);
extern char D_007C2DE0[];
extern "C" void func_00260890(P* p, void* out, int idx) {
    if (idx < 0) {
        func_001FA490(out, D_007C2DE0);
        return;
    }
    O* o = p->o;
    f32* s1;
    if (o->flags[idx] & 2) s1 = (f32*)func_00545270(o, idx);
    else s1 = (f32*)(o->arr + idx * 0x30);
    V4 v(s1[4], s1[5], s1[6], s1[7]);
    *(R*)out = func_001FA1B0(&v);
    C_0084A2C0 c(s1[0], s1[1], s1[2]);
    func_001F9D70(out, &c);
}
