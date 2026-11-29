#include "common.h"
extern "C" void func_001F9760(void*, void*);
class C_0084A2C0 {
public:
    float x, y, z;
    C_0084A2C0(void* p) { func_001F9760(this, p); }
    bool operator==(const C_0084A2C0& o) const { return x == o.x && y == o.y && z == o.z; }
    virtual ~C_0084A2C0() {}
};
class UnkVirt_0041B7E0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(int); virtual void v29(int); };
extern "C" {
extern char* D_00872F48;
int func_001ED750(void*, int, int);
int func_003D5460(const C_0084A2C0&, const C_0084A2C0&, void*, void*, void*, void*, void*);
void func_0041B7E0(char* t) {
    int s0 = func_001ED750(D_00872F48, 0, 0);
    C_0084A2C0 a(D_00872F48 + 0x100);
    C_0084A2C0 b(D_00872F48 + 0xF0);
    if (b == a) return;
    int r = func_003D5460(a, b, t + 0x1D0, t + 0x1E0, t + 0x1F0, t + 0x200, t + 0x1C0);
    if (r > 0) ((UnkVirt_0041B7E0*)t)->v28(s0);
    else if (r < 0) ((UnkVirt_0041B7E0*)t)->v29(s0);
}
}
