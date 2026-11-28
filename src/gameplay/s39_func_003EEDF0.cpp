#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class V { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); };
struct O { char p0[0x1E4]; u8 b1E4; char p1E5[3]; V* f1E8; };
extern "C" void func_000D9530(void*);
extern "C" void func_000D9CF0(void*, void*, int, int);
extern "C" void func_002F39F0(void*);
extern "C" C_0084A2C0 func_001F9D00(int);
extern "C" void func_004E61E0(const C_0084A2C0&);
extern "C" void func_003EEDF0(O* s) {
    if (s->b1E4 != 1) {
        s->f1E8->v17();
        func_000D9530((char*)s + 0x1CC);
        func_000D9CF0((char*)s + 0xC0, (char*)s + 0x1AC, 0x102, 0);
        func_002F39F0((char*)s + 0x1EC);
        func_004E61E0(func_001F9D00((int)s + 0xC0));
    }
}
