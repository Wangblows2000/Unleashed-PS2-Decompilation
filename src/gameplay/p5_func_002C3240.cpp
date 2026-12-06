#include "common.h"
extern "C" s32 func_006AD360(void* p);
extern "C" void func_006AD3C8(void* p);
struct Ent { void* p; s32 pad[4]; };
class Mgr {
public:
    char pad[0x18];
    Ent e[1];
    bool Check(s32 i) {
        s32 j = i * 20; Ent* t = (Ent*)(j + (s32)this + 0x18);
        if (t->p) {
            s32 r = func_006AD360(t->p);
            func_006AD3C8(t->p);
            if (r) return true; return false;
        }
        return false;
    }
};
extern "C" bool func_002C3240(Mgr* m, s32 i) {
    return m->Check(i);
}
