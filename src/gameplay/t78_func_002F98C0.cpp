#include "common.h"
class C_0084A2C0;
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0* d, const C_0084A2C0* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct E_002F98C0 {
    int id; int a; f32 b; int c; C_0084A2C0 v;
    E_002F98C0& operator=(const E_002F98C0& o) { id = o.id; a = o.a; b = o.b; c = o.c; func_000DB420(&v, &o.v); return *this; }
};
struct S_002F98C0 { char pad[0x10]; int n; char pad2[0x1C]; E_002F98C0 e[1]; };
extern "C" void func_002F9FA0(E_002F98C0* e);
extern "C" void func_002F9BF0(S_002F98C0* s);
extern "C" int func_002F98C0(S_002F98C0* s, int id) {
    for (int i = 0; i < s->n; i++) {
        if (s->e[i].id == id) {
            func_002F9FA0(&s->e[i]);
            s->e[i] = s->e[s->n - 1];
            func_002F9FA0(&s->e[s->n - 1]);
            s->n--;
            func_002F9BF0(s);
            return 1;
        }
    }
    return 0;
}
