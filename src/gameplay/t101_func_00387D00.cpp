#include "common.h"
extern "C" void func_001FA490(void*, const void*);
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct V { f32 x, y, z, w; };
struct M { f32 m[16]; M() {} M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
class UnkVirt_00387D00 {
public:
    char p0[0x1C];
    virtual s32 v0();
    virtual s32 v1();
    virtual s32 v2();
    virtual s32 v3();
    virtual s32 v4();
    virtual s32 v5();
    virtual s32 v6();
    virtual s32 v7();
    virtual s32 v8();
    virtual s32 v9();
    virtual s32 v10();
    virtual s32 v11();
    virtual s32 v12();
    virtual s32 v13();
    virtual s32 v14();
    virtual s32 v15();
    virtual s32 v16();
    void* f20; char p24[4]; u8 f28; char p29[3]; s32 f2C; s32 f30;
};
struct R { char p[0xD0]; void* fD0; };
extern "C" void func_002AF3C0(void* p);
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_002AF400();
extern "C" char D_0087C600[];
extern "C" char D_00890D30[];
extern "C" char D_00872CEC;
extern "C" char* D_00873234;
extern "C" char D_007EE230[];
extern "C" char D_007EE240[];
extern "C" R* func_002D6230(void*);
extern "C" M func_001EF350(void*);
extern "C" s32 func_00185FE0(R*);
extern "C" void func_0016C280(void*, const char*, M*);
extern "C" C_0084A2C0 func_001F9CF0(const M&);
extern "C" V func_001F8B20(const C_0084A2C0&, f32);
extern "C" M func_001F8A30(const V&);
extern "C" M func_001FA500(const M&, const M&);
extern "C" C_0084A2C0 func_001F9D00(const M&);
extern "C" void func_001F9D70(M*, const C_0084A2C0&);
extern "C" void func_002AFA30(void*, s32, M*);
extern "C" void func_00387D00(UnkVirt_00387D00* t) {
    if (!t->f28) return;
    R* r = func_002D6230(t->f20);
    s32 cur = t->f30;
    if (cur != t->v16()) t->v11();
    if (t->f2C == -1) return;
    M m = func_001EF350(r->fD0);
    M n;
    if (func_00185FE0(r)) func_0016C280(r->fD0, D_007EE230, &n);
    else func_0016C280(r->fD0, D_007EE240, &n);
    M b = func_001F8A30(func_001F8B20(func_001F9CF0(m), 3.141592f));
    m = func_001FA500(b, m);
    func_001F9D70(&m, func_001F9D00(n));
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00890D30);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    func_002AFA30(D_00873234, t->f2C, &m);
}
