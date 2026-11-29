#include "common.h"
class UnkVirt_00471AB0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(int a, f32 f, int b, int c);
};
struct C : public UnkVirt_00471AB0 { };
extern "C" C* func_00164070();
extern "C" void func_004708C0(C* c, int a);
extern "C" void func_00471AB0() {
    C* c = func_00164070();
    u8 m = *((u8*)c + 0x56D);
    int tab[3] = { 3, 1, 5 };
    if (m == 3) func_004708C0(c, 0);
    else c->v26(tab[m], 0.3f, 0, 0);
}
