#include "common.h"
extern "C" int func_00681890(void* a, void* b);
extern "C" void func_000D71D0(void* self, void* pos, int n, void* val);
struct Str { u32 flag; char buf[4]; void* ptr; };
class UnkObj_00100AD0 { public: char pad[0x18]; virtual void v0(); virtual void v1(void* k); };
class UnkVirt_00100AD0 {
public:
    int pad0; int n; Str** data;
    virtual void v0();
    virtual UnkObj_00100AD0* v1();
};
extern "C" int func_00100AD0(UnkVirt_00100AD0* self, char* key) {
    int i;
    UnkObj_00100AD0* o;
    if (!key || *key == 0) return -1;
    {
        {
            i = 0;
            goto test;
        body:
            {
                Str* s = self->data[i];
                void* a = (s->flag & 1) ? s->ptr : (void*)((char*)s + 1);
                if (func_00681890(a, key) == 0) return i;
            }
            i++;
        test:
            if ((unsigned)i < (unsigned)self->n) goto body;
            o = self->v1();
            if (o) {
                o->v1(key);
                func_000D71D0(self, (char*)self->data + self->n * 4, 1, &o);
                return self->n - 1;
            }
        }
    }
    return -1;
}
