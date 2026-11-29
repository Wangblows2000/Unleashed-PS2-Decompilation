#include "common.h"
class UnkVirt_0014D9D0 { public: virtual void v0(); virtual void v1(); s32 rc; char pad[0x10]; s32 f18; };
union U { f32 f; UnkVirt_0014D9D0* p; s32 i; };
struct V {
    u32 type; U u;
    V(u32 t, UnkVirt_0014D9D0* p) { type = t; u.p = p; if (type & 0x08000000) u.p->rc++; }
    ~V() { if (type & 0x08000000) { if (--u.p->rc == 0) u.p->v1(); } }
    V& operator=(const V& o) {
        U ou = u; u32 ot = type;
        u = o.u; type = o.type;
        if (type & 0x08000000) u.p->rc++;
        if (ot & 0x08000000) { if (--ou.p->rc == 0) ou.p->v1(); }
        return *this;
    }
};
struct Self { char pad[0x80]; void* ctx; };
extern "C" char D_007AC0D8[];
extern "C" char D_007AC0E0[];
extern "C" char D_007AC0E8[];
extern "C" char D_007AC0F0[];
extern "C" char D_007AC0F8[];
extern "C" void* func_00149EE0(void* c, s32 n);
extern "C" double func_00688688(f32 x);
extern "C" int func_00681230(void* b, const char* f, ...);
extern "C" void func_001576B0(Self* s, V* k);
extern "C" s32 func_001572A0(Self* s, UnkVirt_0014D9D0* p, s32 a, s32 b, V* o);
extern "C" s32 func_0014E080(V* k);
extern "C" UnkVirt_0014D9D0* func_0013EB80(void* c, void* r, s32 n);
extern "C" void func_0014D9D0(Self* self, V* key, V* out) {
    switch (key->type) {
    case 0x08000010:
        *out = *key;
        return;
    case 0x05000004: {
        void* b = func_00149EE0(self->ctx, 0x33);
        func_00681230(b, D_007AC0D8, func_00688688(key->u.f));
        break;
    }
    case 0x05000002: {
        void* b = func_00149EE0(self->ctx, 0x33);
        func_00681230(b, D_007AC0E0, key->u.i);
        break;
    }
    case 0x01000008: {
        const char* s;
        if (key->u.i != 0) s = D_007AC0E8; else s = D_007AC0F0;
        func_00681230(func_00149EE0(self->ctx, 6), s);
        break;
    }
    case 0x0A000020:
    case 0x0A000080:
    case 0x0A008000:
        if (key->u.p->f18 != 0) {
            func_001576B0(self, key);
            if (func_001572A0(self, key->u.p, 0xF, 1, out) != 0 && out->type == 0x08000010) return;
        }
    default: {
        void* b = func_00149EE0(self->ctx, 0x18);
        func_00681230(b, D_007AC0F8, func_0014E080(key), key->u.i);
        break;
    }
    }
    void* r = func_00149EE0(self->ctx, -1);
    *out = V(0x08000010, func_0013EB80(self->ctx, r, -1));
}
