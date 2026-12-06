#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
class UnkVirt_0048A690 {
public:
    virtual ~UnkVirt_0048A690();
    u16 mem;
    s16 ref;
};
struct V4_48 {
    f32 x, y, z, w;
};
struct M48 { f32 m[16]; };
struct S48 { char pad[0x10]; };
struct T48A690 {
    char pad0[0x50];
    u8 b50;
    char pad51[0x328 - 0x51];
    UnkVirt_0048A690* p328;
    char pad32C[0x360 - 0x32C];
    char o360[0x3A0 - 0x360];
    char o3A0[0x3E0 - 0x3A0];
    char o3E0[0x420 - 0x3E0];
    s32 i420;
    char pad424[0x450 - 0x424];
    f32 f450;
    f32 f454;
};
extern "C" void* D_00872F58;
extern "C" s32 D_00872FA4;
extern "C" f32 D_008702D4;
extern "C" f32 D_0087046C;
extern "C" char D_007FEEB0[];
extern "C" void func_0023AF60(void*, s32);
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" UnkVirt_0048A690* hkpCapsuleShape_Construct(void*, const V4_48&, const V4_48&, f32);
extern "C" void func_001FA500(M48*, void*, void*);
extern "C" void func_000DCC90(S48*, const char*);
extern "C" s32 func_0023AD70(void*, S48*, void*, s32, M48*);
extern "C" void func_000D2760(S48*, s32);
extern "C" void func_0023AF90(void*, s32, s32);
extern "C" void func_001FA0A0(void*);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" void func_001F9EC0(void*, s32);
extern "C" void func_001F9D10(void*, const CVector&);
extern "C" void BossLaser_RebuildCapsuleCollider(T48A690* s) {
    S48 str;
    M48 mt;
    V4_48 hv;
    V4_48 zv;
    if (s->i420 >= 0) func_0023AF60(s, s->i420);
    UnkVirt_0048A690* r = s->p328;
    if (r && r->mem != 0) {
        if (--r->ref == 0) delete r;
    }
    UnkVirt_0048A690* m = (UnkVirt_0048A690*)func_00552A30(D_00872F58, 0x40, 0x26);
    m->mem = 0x40;
    if (m) {
        hv.y = s->f454; hv.x = 0.0f; hv.z = 0.0f; hv.w = 0.0f;
        zv.x = 0.0f; zv.y = 0.0f; zv.z = 0.0f; zv.w = 0.0f;
        m = hkpCapsuleShape_Construct(m, zv, hv, s->f450);
    }
    s->p328 = m;
    func_001FA500(&mt, s->o360, s->o3A0);
    func_000DCC90(&str, D_007FEEB0);
    s->i420 = func_0023AD70(s, &str, s->p328, D_00872FA4, &mt);
    func_000D2760(&str, -1);
    func_0023AF90(s, s->i420, 0);
    func_001FA0A0(s->o3E0);
    if (s->b50 == 0) {
        f32 f = D_008702D4 * s->f450;
        func_001FA090(s->o3E0, f, 1.0f, f);
    } else {
        f32 f = D_0087046C * s->f450;
        func_001FA090(s->o3E0, f, 1.0f, f);
    }
    func_001F9EC0(s->o3E0, 0x4000);
    func_001F9D10(s->o3E0, CVector(0.0f, s->f454, 0.0f));
}
/* BossLaser_RebuildCapsuleCollider was func_0048A690 (address 0x0048A690); evidence: analysis/naming/names.csv */
