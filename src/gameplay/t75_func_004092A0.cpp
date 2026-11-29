#include "common.h"
extern "C" char D_007F6C70[];
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 func_0011AB80(void* L, char* m);
extern "C" s32 func_0021FFA0(void* L, s32 n);
extern "C" void* func_0021FFD0(void* L, s32 i);
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0;
extern "C" C_0084A2C0* func_00317830(void* o);
extern "C" void func_00409380(char* self, C_0084A2C0* v);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(const C_0084A2C0* s) { func_001F9760(this, s); } virtual ~C_0084A2C0() {} };
struct Z {};
inline bool get(void* p, void*& v, Z) {
    if (func_0021FFA0(p, 2)) {
        v = func_0021FFD0(p, 2);
        return true;
    }
    return false;
}
extern "C" s32 func_004092A0(char* self, void* L) {
    if (func_00119AD0(L) != 2) return func_0011AB80(L, D_007F6C70);
    void* o;
    if (!get(L, o, Z())) return func_0011AB80(L, D_007F6C70);
    C_0084A2C0 t(func_00317830(o));
    func_00409380(self, &t);
    return 0;
}
