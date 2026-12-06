#include "common.h"
struct F2 { f32 a, b; };
struct L12 { char pad[12]; };
extern "C" F2 func_00223880(L12* p, s32 n);
extern "C" void SquirrelObject_ConstructFromHandle(void* self, F2 v);
class CD_SquirrelObject { public: char pad[12]; CD_SquirrelObject(L12* s) { SquirrelObject_ConstructFromHandle(this, func_00223880(s, 1)); } ~CD_SquirrelObject(); };
class CO_001F5340_001F4700 { public: char pad[12]; CO_001F5340_001F4700(const CD_SquirrelObject& s, char* n); ~CO_001F5340_001F4700(); };
extern "C" char D_007C5CC0[];
extern "C" void func_00223900(L12* p);
extern "C" s32 func_00223E50(L12* p, s32 a, s32 b);
extern "C" s32 func_00223E40(L12* p);
extern "C" s32 func_00223DD0(L12* p, s32 a, s32 b);
extern "C" void func_001F5720(CD_SquirrelObject* p, s32* out);
extern "C" s32 func_00223870();
extern "C" s32 func_001F4DF0(CO_001F5340_001F4700* p, s32 v);
extern "C" s32* func_002242C0(s32* out) {
    L12 s;
    s32 id;
    func_00223900(&s);
    out[0] = func_00223E50(&s, 1, 0);
    out[1] = func_00223DD0(&s, func_00223E40(&s), 0);
    CD_SquirrelObject a(&s);
    func_001F5720(&a, &id);
    s32 r = func_00223870();
    if (id != r) {
        CO_001F5340_001F4700 b(a, D_007C5CC0);
        out[0] = func_001F4DF0(&b, func_00223870());
    }
    return out;
}
