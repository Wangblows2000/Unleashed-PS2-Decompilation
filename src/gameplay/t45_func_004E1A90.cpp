#include "common.h"
class UnkVirt_004E1A90 {
public:
    char pad[0x114];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(void* a, void* e, int n);
    virtual void v7(void* a, void* e);
};
struct E4E1A90 { s32 type; char pad[0x18]; };
struct O4E1A90 { char pad[8]; E4E1A90* arr; };
extern "C" void func_004E1A90(UnkVirt_004E1A90* self, O4E1A90* o, u32* flags, s32 idx) {
    E4E1A90* e = &o->arr[idx];
    switch (e->type) {
    case 0x10:
        if ((*flags & 0xC) == 0xC) {
            self->v6(self, e, 7);
        } else {
            self->v7(self, e);
        }
        break;
    }
}
