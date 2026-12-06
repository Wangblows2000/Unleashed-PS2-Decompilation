#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
class CC_001F93C0 : public C_0084A2C0 { public: CC_001F93C0(const C_0084A2C0& o); };
inline const V& cr(const V& x) { return x; }
struct E { char pad[0x10]; char f10[0x18]; void* f28; char pad2C[4]; };
struct Arr { E* data; s32 n; };
struct Self { char pad[0x10]; char* f10; };
extern "C" {
void func_0016E880(char* o, V* v);
void* func_001F12D0(void* p);
s32 func_00182E50(char* o);
s32 func_001856C0(char* o, s32 n);
s32 func_0018F640(char* o, void* p);
V func_001F11E0(void* p);
V func_00183250(char* o);
f32 func_001F9300(V* a, V* b);
f32 func_0067AFC8(f32 x);
void func_00178640(char* p, s32 n);
void func_00185F10(f32 f, char* o, V* a, V* b);
void func_00186020(char* o, V* c);
}
extern "C" void CSonicProxyListener_vfunc01(Self* self, Arr* arr) {
    V v;
    func_0016E880(self->f10, &v);
    for (s32 i = 0; i < arr->n; i++) {
        void* k = func_001F12D0(arr->data[i].f28);
        if (func_00182E50(self->f10)) continue;
        if (!func_001856C0(self->f10, 0x40) && !func_001856C0(self->f10, 0x3E) && func_0018F640(self->f10, k)) {
            CC_001F93C0 a(cr(func_001F11E0(arr->data[i].f10)));
            CC_001F93C0 b(cr(func_00183250(self->f10)));
            CC_001F93C0 c(v);
            if (func_001F9300(&a, &b) < 0.0f) {
                f32 d = func_001F9300(&a, &c);
                if (d < -func_0067AFC8(1.22173023223876953125f)) {
                    func_00178640(self->f10 + 0x120, 5);
                    func_00185F10(0.0f, self->f10, &a, &b);
                    func_00186020(self->f10, &c);
                    return;
                }
            }
        }
    }
}
/* CSonicProxyListener_vfunc01 was func_002DDCA0 (address 0x002DDCA0); evidence: analysis/naming/names.csv */
