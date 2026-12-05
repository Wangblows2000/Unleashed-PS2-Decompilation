#include "common.h"
class UnkVirt_0014D300 { public: virtual void v0(); virtual void v1(); };
class RC_0014D300 : public UnkVirt_0014D300 { public: s32 rc; };
struct Val {
    u32 type;
    union { s32 i; u32 u; f32 f; RC_0014D300* p; char* c; };
    Val() { type = 0x01000001; p = 0; }
    ~Val() {
        if (type & 0x08000000) {
            if (--p->rc == 0) p->v1();
        }
    }
};
extern "C" int func_00681890(const char*, const char*);
extern "C" void func_001576B0(void*, Val*);
extern "C" int func_001572A0(void*, void*, int, int, Val*);
extern "C" void func_001360E0(void*, Val*, Val*);
extern "C" int func_0014D300(void* ctx, Val* a, Val* b, s32* out) {
    if (a->type == b->type) {
        if (a->i == b->i) {
            *out = 0;
            return 1;
        }
        Val tmp;
        switch (a->type) {
        case 0x08000010:
            *out = func_00681890(a->c + 0x1C, b->c + 0x1C);
            return 1;
        case 0x05000002:
            *out = a->i - b->i;
            return 1;
        case 0x05000004:
            *out = (a->f < b->f) ? -1 : 1;
            return 1;
        case 0x0A000020:
        case 0x0A000080:
        case 0x0A008000:
            if (*(s32*)(a->c + 0x18)) {
                func_001576B0(ctx, a);
                func_001576B0(ctx, b);
                if (func_001572A0(ctx, a->p, 0xA, 2, &tmp)) goto found;
            }
        default:
            *out = (a->u < b->u) ? -1 : 1;
            return 1;
        }
    found:
        if (tmp.type != 0x05000002) {
            func_001360E0(ctx, a, b);
            return 0;
        }
        *out = tmp.i;
        return 1;
    }
    if ((a->type & 0x04000000) && (b->type & 0x04000000)) {
        if (a->type == 0x05000002 && b->type == 0x05000004) {
            if ((f32)a->i == b->f) {
                *out = 0;
                return 1;
            }
            if ((f32)a->i < b->f) {
                *out = -1;
                return 1;
            }
            *out = 1;
            return 1;
        } else {
            if (a->f == (f32)b->i) {
                *out = 0;
                return 1;
            }
            if (a->f < (f32)b->i) {
                *out = -1;
                return 1;
            }
            *out = 1;
            return 1;
        }
    }
    if (a->type == 0x01000001) {
        *out = -1;
        return 1;
    }
    if (b->type == 0x01000001) {
        *out = 1;
        return 1;
    }
    func_001360E0(ctx, a, b);
    return 0;
}
