#include "common.h"
struct Str {
    u32 f; char pad[4]; const char* p;
    const char* c_str() const { return (f & 1) ? p : (const char*)this + 1; }
};
struct Res { char pad[0x10]; void* h; Str name; };
struct Obj { char pad[0x4C]; Res* r; };
extern "C" void func_00217920(void* h, const char* n);
extern "C" void func_002194A0(void* d, void* h, const char* n, void* x, s32 k);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
struct Bs { Bs(void* h, const char* n, void* x) { func_002194A0(this, h, n, x, 1); } };
class C_00850390 : public Bs { public: C_00850390(void* h, const char* n, void* x) : Bs(h, n, x) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00422150(Obj* s, void* x) {
    if (s->r->h == 0) return;
    func_00217920(s->r->h, s->r->name.c_str());
    C_00850390 a(s->r->h, s->r->name.c_str(), x);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
}
