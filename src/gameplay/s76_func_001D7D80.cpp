#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
extern "C" void func_002021F0(void*, int);
extern "C" CVector func_0016DE60(void*);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" u8 func_002021D0(void*, CVector&, CVector&, CVector&, int);
extern "C" int func_00201C00(int);
extern "C" int func_0010BB70(int);
extern "C" int func_001D7D80(char* s, int* out, int a2, f32 f) {
    *out = 0;
    func_002021F0(*(void**)(s + 0xD88), a2);
    struct Q { int a, b, c, d; } q;
    CVector ab[2];
    u8 ok;
    {
        CVector c = func_0016DE60(s);
        CVector d = func_0016DE60(s);
        CVector e(0.0f, -f, 0.0f);
        CVector g = func_000ED300(d, e);
        ok = func_002021D0(*(void**)(s + 0xD88), ab[0], c, g, 1);
    }
    if (ok) {
        int r = func_00201C00(q.a);
        if (r) {
            *out = func_0010BB70(r);
            return 1;
        }
    }
    return 0;
}
