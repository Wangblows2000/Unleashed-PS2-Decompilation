#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {} };
struct CO_000DCC90_000D2760 {
    char pad[0xC];
    CO_000DCC90_000D2760(const char* a);
    ~CO_000DCC90_000D2760();
};
extern "C" {
extern const C_0084A2C0 D_007C2DD0;
extern char* D_0087136C;
extern f32 D_008730F0;
char* func_00170A40();
void func_001699C0(char*, C_0084A2C0*);
f32 func_00184210(char*);
void func_001F94D0(C_0084A2C0*, f32);
f32 func_0017F480(char*);
void func_001873A0(char*, f32, f32);
C_0084A2C0 func_0016DE60(char*);
void func_001F93A0(C_0084A2C0*);
C_0084A2C0 func_001F93C0(const C_0084A2C0&);
C_0084A2C0 func_001869B0(char*, C_0084A2C0*, int, int, f32);
void func_001F92E0(C_0084A2C0*, const C_0084A2C0&);
void func_0018B3C0(char*);
int func_00182E50(char*);
C_0084A2C0 func_00184270(char*);
f32 func_001F9300(const C_0084A2C0*, const C_0084A2C0&);
int func_00167510(s32, s32*, f32*, int);
f32 func_00167660(s32);
C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
void func_001834F0(char*, C_0084A2C0*, f32);
void func_00261160(char*);
int func_001856C0(char*, int);
void func_0016E580(char*, CO_000DCC90_000D2760*);
}
static inline f32 getk(char* o, int idx) {
    s32 h;
    f32 w;
    if (func_00167510(*(s32*)(o + 0x114), &h, &w, idx)) return w * func_00167660(h);
    return D_008730F0;
}
extern "C" void func_00260B20(char* s) {
    char* o = func_00170A40();
    C_0084A2C0 a;
    func_001699C0(s, &a);
    func_001F94D0(&a, func_00184210(o));
    func_001873A0(o, func_0017F480(o), 3.141592f);
    C_0084A2C0 b(D_007C2DD0);
    C_0084A2C0 c(D_007C2DD0);
    C_0084A2C0 d = func_0016DE60(o);
    func_001F93A0(&a);
    C_0084A2C0 e = func_001F93C0(a);
    func_001F92E0(&c, func_001869B0(o, &a, 0, 1, func_0017F480(o)));
    func_0018B3C0(o);
    if (func_00182E50(o)) {
        func_001F92E0(&b, c);
    } else {
        bool p = func_001F9300(&c, func_00184270(o)) > 0.0f;
        f32 k = p ? getk(o, 6) : getk(o, 7);
        func_001F92E0(&b, func_0016F6D0(c, k));
    }
    func_001834F0(o, &b, func_0017F480(o));
    func_00261160(s);
    if (func_001856C0(o, 0x23)) {
        CO_000DCC90_000D2760 str(D_0087136C);
        func_0016E580(o, &str);
    }
}
