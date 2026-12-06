#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
struct CO_000DCC90_000D2760 {
    u32 f; u32 n; char* p;
    CO_000DCC90_000D2760(const char*);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
class boost_any_placeholder { public: boost_any_placeholder() {} virtual ~boost_any_placeholder(); };
class boost_any_holder_bool : public boost_any_placeholder {
public:
    u8 b4;
    boost_any_holder_bool(u8 b) : b4(b) {}
    virtual ~boost_any_holder_bool();
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct AP { boost_any_placeholder* p; AP& operator=(boost_any_placeholder* n) { boost_any_placeholder* old = p; p = n; delete old; return *this; } };
struct MapNode { char pad[0xC]; AP v; };
extern "C" MapNode* func_001761D0(char*, const Str&);
static inline void put(boost_any_placeholder* n, AP& a) { a = n; }
extern "C" int func_00182E50(char*);
extern "C" void func_001E05F0(char*);
extern "C" int func_001856C0(char*, int);
extern "C" int func_001DC4D0(char*);
extern "C" int func_001E24D0(char*);
extern "C" int func_0016DF70(char*, int);
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" void func_001DC420(char*);
extern "C" char D_007BDD18[];
extern "C" f32 D_00872F28;
static inline bool A(char* o) {
    if (!func_001DC4D0(o)) {
        if (!func_001E24D0(o) && func_0016DF70(o, 8)) return true;
    }
    return false;
}
static inline bool B(char* o, char* self) {
    if (func_0016DF70(o, 4) || func_0016DF70(o, 2)) {
        bool flag = true;
        if (func_0016DF70(o, 2)) flag = false;
        put(new boost_any_holder_bool(flag), func_001761D0(self + 0x28, Str(D_007BDD18))->v);
        return true;
    }
    return false;
}
extern "C" int func_001DBE80(char* o, char* self, int* out) {
    int h;
    f32 r;
    *out = 0;
    if (!func_00182E50(o)) return 0;
    func_001E05F0(o);
    if (!func_001856C0(o, 7)) {
    if (A(o)) {
        f32 lim;
        if (func_00167510(*(int*)(o + 0x114), &h, &r, 0x134)) lim = r * func_00167660(h); else lim = D_00872F28;
        if (!(*(f32*)(o + 0xDFC) / ((f32)*(u32*)(o + 0xE08) * lim) <= 0.01f)) {
            func_001DC420(o);
            return 1;
        }
    }
    if (func_0016DF70(o, 1)) {
        *out = 2;
        return 1;
    }
    if (B(o, self)) {
        *out = 1;
        return 1;
    }
    }
    return 0;
}
