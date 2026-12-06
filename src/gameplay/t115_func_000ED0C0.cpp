#include "common.h"
extern "C" void CVector_Construct2(void* p);
extern "C" void CVector_Construct3(void* p, f32 a, f32 b, f32 c);
extern "C" void CVector_Destruct(void* p, int f);
extern "C" void func_002F6220(void* p);
struct V {
    f32 x, y, z, w;
    V() { CVector_Construct2(this); }
    V(f32 a, f32 b, f32 c) { CVector_Construct3(this, a, b, c); }
    ~V() { CVector_Destruct(this, -1); }
};
struct Z { char pad[0x10]; Z() { func_002F6220(this); } };
struct Q { char pad[0x10]; };
extern "C" char D_0087F7B0[];
extern "C" s32 D_00872FAC;
extern "C" void* func_000ED370();
extern "C" s32 func_0010D340(void* d);
extern "C" char* func_000EA5E0(void* d);
extern "C" s32 func_000E77C0(void* d);
extern "C" void func_002F62A0(void* a, V* pos, V* out, s32 n, u16 id);
extern "C" void func_000ED360(V* p, f32 a, f32 b, f32 c);
extern "C" Q func_001F8AC0(const V& v, int n);
extern "C" void func_000ED310(V* d, const Q& q);
extern "C" V func_000ED300(const V& a, const V& b);
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" void* func_000E77B0();
extern "C" void* func_001ECFA0(void* p);
extern "C" s32 func_001F2790(void* p, V* a, V* b, V* c, V* d, s32 k);
extern "C" V func_000DB420(V* d, const V& s);
extern "C" s32 func_000E7D50(void* d);
extern "C" void func_000ED0C0(void* self, V* pos, V* out) {
    if (func_000ED370()) {
        Z z;
        u16 id = 0;
        if (func_0010D340(D_0087F7B0)) id = *(u16*)(func_000EA5E0(D_0087F7B0) + 0x32);
        void* x = func_000ED370();
        func_002F62A0(x, pos, out, func_000E77C0(D_0087F7B0), id);
    } else {
        func_000ED360(pos, 0.0f, 3.0f, 0.0f);
        V t(0.0f, 1.0f, 0.0f);
        func_000ED310(out, func_001F8AC0(t, 0x8000));
    }
    V a;
    V b;
    V c = func_000ED300(*pos, V(0.0f, 3.0f, 0.0f));
    V d = func_000ED2F0(*pos, V(0.0f, 3.0f, 0.0f));
    if (func_001F2790(func_001ECFA0(func_000E77B0()), &a, &b, &c, &d, D_00872FAC)) {
        func_000DB420(pos, a);
        if (func_000E7D50(D_0087F7B0) == 1) pos->y = pos->y + 0.049999997f;
    }
}
