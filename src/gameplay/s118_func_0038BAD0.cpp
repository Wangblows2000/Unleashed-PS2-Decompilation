#include "common.h"
class UnkVirt_0038BAD0 {
public:
    char pad[0x10];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(f32 x); virtual void v7(f32* p);
};
struct M { UnkVirt_0038BAD0* o; };
struct Cmd { int type; f32 f; };
extern "C" char* D_00872CE8;
extern "C" f32 D_00871B8C;
extern "C" int func_0038BAD0(int a, Cmd* c) {
    char* g = D_00872CE8;
    if (g) {
        UnkVirt_0038BAD0* s = *(UnkVirt_0038BAD0**)(g + 8);
        if (s) {
            switch (c->type) {
            case 0:
            case 1:
                if (c->type == 0) s->v2(); else s->v3();
                s->v6(c->f);
                break;
            case 2:
            case 3: {
                f32 d = D_00871B8C;
                if (c->type == 2) s->v2(); else s->v3();
                s->v6(c->f);
                s->v7(&d);
                break;
            }
            }
        }
    }
    return 1;
}
