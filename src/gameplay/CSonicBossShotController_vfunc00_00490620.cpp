/*
 * CSonicBossShotController_vfunc00 -- SLUS_218.46, 0x00490620, 1164 bytes. Names are placeholders.
 * Loads settings from a parameter tree (func_001F5230 has-key, func_001F5340 child, SquirrelObject_GetValueInt child by
 * index, SqObject_GetSize count, func_002A4060 float field): a count and a float under key 0x007FF208, then
 * allocates the 0x40-byte object (hkpCapsuleShape_Construct) and count 0x290-byte objects (CSonicBossShot_Construct), then two
 * tables of 24-byte and 8-byte float records. Same helper idioms as src/overlays/t70_func_00927100.cpp.
 * TENTATIVE: all field meanings.
 */
#include "common.h"
struct S12nY00490620 {
    s32 a, b;
};
class CD_SquirrelObject {
public:
    CD_SquirrelObject() {}
    ~CD_SquirrelObject();
    s32 h;
    S12nY00490620 y;
};
struct S12nZ00490620 {
    s8 v;
};
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
extern "C" s32 D_00872F58;
extern "C" void* func_00552A30(s32 pool, u32 n, s32 tag);
class CC_hkpCapsuleShape {
public:
    char pad[0x40];
    CC_hkpCapsuleShape(f32 f, const V4& a, const V4& b);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((char*)p + 4) = n;
        return p;
    }
};
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) {
    return func_000D6BD0(n);
}
class CC_CSonicBossShot {
public:
    char pad[0x290];
    CC_CSonicBossShot(CC_hkpCapsuleShape* o);
};
struct S12nPair00490620 {
    f32 a, b;
};
struct S12nRec00490620 {
    f32 f0, f4, f8, fC;
    S12nPair00490620* p10;
    u32 n14;
};
struct S12nSelf00490620 {
    u8 pad0[0xC];
    CC_hkpCapsuleShape* wC;
    CC_CSonicBossShot** w10;
    u32 w14;
    S12nRec00490620* w18;
    u32 w1C;
};
extern "C" {
extern void* D_00872F70;
extern char D_007FF208[];
extern char D_007FF218[];
extern char D_007FF220[];
extern char D_007FF230[];
extern char D_007FF240[];
extern char D_007FF250[];
extern char D_007FF260[];
extern char D_007FF270[];
extern char D_007FF280[];
extern char D_007FF290[];
extern char D_007FF2A0[];
void func_0048FF60(S12nSelf00490620* self);
s32 func_001F5230(void* src, const char* key);
CD_SquirrelObject func_001F5340(const void* src, const char* key);
CD_SquirrelObject SquirrelObject_GetValueInt(const CD_SquirrelObject& t, s32 i);
s32 SqObject_GetSize(const CD_SquirrelObject& t);
void sq_pushobject(void* d, S12nY00490620 y);
s32 sq_getinteger_Wrapper4(S12nZ00490620 c, void* d, s32 n);
f32 func_001F4520(S12nZ00490620 c, void* d, s32 n);
void func_00119B70(void* d);
void* func_000D6BE0(int n);
f32 func_002A4060(S12nSelf00490620* self, const CD_SquirrelObject& t, s32 i, const char* key, f32 def);
}

static inline s32 GetInt(const CD_SquirrelObject& t) {
    sq_pushobject(D_00872F70, t.y);
    s32 v = sq_getinteger_Wrapper4(S12nZ00490620(), D_00872F70, -1);
    func_00119B70(D_00872F70);
    return v;
}
static inline f32 GetFloat(const CD_SquirrelObject& t) {
    sq_pushobject(D_00872F70, t.y);
    f32 v = func_001F4520(S12nZ00490620(), D_00872F70, -1);
    func_00119B70(D_00872F70);
    return v;
}

extern "C" void CSonicBossShotController_vfunc00(S12nSelf00490620* self, void* src) {
    func_0048FF60(self);
    f32 f = 0.0f;
    if (func_001F5230(src, D_007FF208)) {
        self->w14 = GetInt(func_001F5340(&func_001F5340(src, D_007FF208), D_007FF218));
        f = GetFloat(func_001F5340(&func_001F5340(src, D_007FF208), D_007FF220));
    }
    if (self->w14 == 0) {
        return;
    }
    if (f > 0.0f) {
        self->wC = new CC_hkpCapsuleShape(f, V4(0.0f, -5.0f, 0.0f, 0.0f), V4(0.0f, 0.0f, 0.0f, 0.0f));
    }
    self->w10 = (CC_CSonicBossShot**)func_000D6BE0(self->w14 << 2);
    for (u32 i = 0; i < self->w14; i++) {
        self->w10[i] = new CC_CSonicBossShot(self->wC);
    }
    if (func_001F5230(src, D_007FF230)) {
        CD_SquirrelObject t = func_001F5340(src, D_007FF230);
        self->w1C = SqObject_GetSize(t);
        self->w18 = (S12nRec00490620*)func_000D6BE0(self->w1C * 24);
        for (u32 j = 0; j < self->w1C; j++) {
            self->w18[j].f0 = func_002A4060(self, t, j, D_007FF240, 0.0f);
            self->w18[j].f4 = func_002A4060(self, t, j, D_007FF250, 0.0f);
            self->w18[j].f8 = func_002A4060(self, t, j, D_007FF260, 0.0f);
            self->w18[j].fC = func_002A4060(self, t, j, D_007FF270, 0.0f);
        }
    }
    if (self->w1C == 0) {
        return;
    }
    if (!func_001F5230(src, D_007FF280)) {
        return;
    }
    CD_SquirrelObject g = func_001F5340(src, D_007FF280);
    for (u32 k = 0; k < self->w1C; k++) {
        CD_SquirrelObject h = SquirrelObject_GetValueInt(g, k);
        self->w18[k].n14 = SqObject_GetSize(h);
        if (self->w18[k].n14 != 0) {
            self->w18[k].p10 = (S12nPair00490620*)func_000D6BE0(self->w18[k].n14 * 8);
            for (u32 m = 0; m < self->w18[k].n14; m++) {
                self->w18[k].p10[m].a = func_002A4060(self, h, m, D_007FF290, 0.0f);
                self->w18[k].p10[m].b = func_002A4060(self, h, m, D_007FF2A0, 0.0f);
            }
        }
    }
}
/* CSonicBossShotController_vfunc00 was func_00490620 (address 0x00490620); evidence: analysis/naming/names.csv */
