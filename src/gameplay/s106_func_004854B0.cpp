#include "common.h"
extern "C" void* func_001F7D20(int);
extern "C" void* func_000FDA10(void*, int);
struct A { char b[0x20]; };
struct B { char b[0x1C]; };
struct Cc { char b[0x28]; };
class O { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();  virtual int v32(); char pad2[0x1B4 - 0x20]; A a; B b; Cc c; };
extern "C" void func_003D7B70(A*, int, int);
extern "C" void func_000DA540(B*, A*, void*);
extern "C" void func_003D7F10(Cc*, A*, int);
extern "C" void func_003D8080(Cc*, int, int);
extern "C" void func_003D82B0(Cc*, int);
extern "C" void func_003D83D0(Cc*, f32);
extern "C" void func_004854B0(O* self) {
    void* h = func_001F7D20(self->v32());
    void* t = func_000FDA10(func_000FDA10(h, 0), 0);
    func_003D7B70(&self->a, *(int*)((char*)t + 0x14), 1);
    func_000DA540(&self->b, &self->a, func_000FDA10(h, 1));
    func_003D7F10(&self->c, &self->a, 1);
    void* u = func_000FDA10(func_000FDA10(h, 2), 0);
    func_003D8080(&self->c, 0, *(int*)((char*)u + 0x14));
    func_003D82B0(&self->c, 0);
    func_003D83D0(&self->c, 0.0f);
}
