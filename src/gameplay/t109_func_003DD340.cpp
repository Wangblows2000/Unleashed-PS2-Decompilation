#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
extern "C" void func_001FA490(void* d, const void* s);
class M40 { public: f32 m[16]; M40(const M40& o); M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; } };
class Q10 { public: f32 q[4]; Q10(const Q10& o); };
struct XD { char pad[0xD0]; void* mD0; char p2[0x114 - 0xD4]; void* m114; };
class UnkVirt_003DD340 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual int v16();
    void* m20; char p24[4]; u8 m28; u8 m29;
};
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" char D_0087C600[];
extern "C" char D_00891490[];
extern "C" f32 D_0087355C;
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, int f);
extern "C" void func_00539F80(void* o, void* d, void* c);
extern "C" int func_002AF780(void* m, int id, void* buf, void* p, int z);
extern "C" XD* func_002D6230(void* p);
extern "C" M40 func_001EF2E0(void* p);
extern "C" V func_001F9CF0(const M40* m);
extern "C" Q10 func_001F8B20(const V& v, f32 a);
extern "C" M40 func_001F8A30(const Q10* q);
extern "C" int func_00167510(void* t, void** a, f32* b, int id);
extern "C" f32 func_00167660(void* a);
extern "C" V func_001FA620(const M40* m, const V* v);
extern "C" M40 func_001FA500(const M40* a, const M40* b);
extern "C" V func_0016DE60(XD* x);
extern "C" V func_000ED300(const V* a, const V* b);
extern "C" void func_001F9D70(M40* m, const V& v);
extern "C" void func_001FA090(M40* m, f32 a, f32 b, f32 c);
static inline void* inst() {
    if (D_00873234 == 0) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00891490);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_003DD340(UnkVirt_003DD340* s) {
    void* pa;
    f32 qa;
    if (!s->m28) return;
    if (s->m29 == 1) return;
    XD* x = func_002D6230(s->m20);
    M40 m = func_001EF2E0(x->mD0);
    M40 d = func_001F8A30(&func_001F8B20(func_001F9CF0(&m), 3.141592f));
    f32 h;
    if (func_00167510(x->m114, &pa, &qa, 0x125)) h = qa * func_00167660(pa); else h = D_0087355C;
    V c = func_001FA620(&m, &V(0.0f, h, 0.0f));
    m = func_001FA500(&d, &m);
    func_001F9D70(&m, func_000ED300(&func_0016DE60(x), &c));
    func_001FA090(&m, 1.0f, 1.0f, 1.0f);
    func_002AF780(inst(), s->v16(), &m, 0, 1);
}
