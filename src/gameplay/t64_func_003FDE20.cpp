#include "common.h"
class UnkVirt_003FDE20 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
};
struct M { char b[4]; };
class Obj : public UnkVirt_003FDE20 { public: char pad2[0x1FC - 0x20]; M m; char pad3[0x250 - 0x200]; f32 t; };
extern "C" f32 func_001F7E30(Obj* s, f32 dt);
extern "C" void func_003D80C0(void* p, f32 v);
extern "C" s32 func_001F8300(void* a, void* b);
extern "C" void func_003FE1A0(Obj* s);
extern "C" void func_003D83D0(void* p, f32 v);
extern "C" void func_003D84C0(void* p, f32 v);
extern "C" void func_003FDE20(Obj* s, f32 dt) {
    func_003D80C0(&s->m, func_001F7E30(s, dt));
    f32 t = s->t;
    if (t > 0.0f) {
        s->t = t - dt;
    } else if (func_001F8300((char*)s + 0x230, (char*)s + 0xC0) != 0) {
        s->t = 0.25f;
        s->v27();
        func_003FE1A0(s);
        func_003D83D0(&s->m, 0.0f);
        func_003D84C0(&s->m, 1.0f);
    }
}
