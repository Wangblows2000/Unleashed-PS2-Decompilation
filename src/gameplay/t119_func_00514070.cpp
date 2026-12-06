#include "common.h"
struct S18 { const char* name; char p[0x14]; };
struct V2 { f32 x, y; };
struct Ob { void* vt; char p[4]; };
extern "C" {
extern const char* D_00815D98[];
extern const char* D_00815DB0[];
extern const char* D_00815DC8[];
extern const char* D_00815DE0[];
extern char D_00816738[], D_00816740[];
extern u8 D_00850390[], D_00850380[];
void func_00218A10(Ob* o, void* p, const char* n);
void* func_002864C0(Ob* o);
void func_00287870(Ob* o, void* p, const char* n);
V2 func_002825F0(void* p);
void CSDLIB_RCPtrAbs_Construct2(Ob* o, s32 f);
void func_00343CA0(void* m, s32 id, f32 x, f32 y);
void func_00343E10(void* m, s32 id, f32 x);
void func_00343F60(void* m, s32 id, f32 y);
void func_003449F0(void* m, s32 id, s32 n);
void func_003462C0(void* m, s32 id, s32 a, s32 b);
void func_003400B0(void* m);
}
class CC_00287870 { public: void* vt; char p[4]; CC_00287870(void* p, const char* n); ~CC_00287870() { vt = D_00850380; CSDLIB_RCPtrAbs_Construct2((Ob*)this, 0); } };
class CC_00218A10 { public: void* vt; char p[4]; CC_00218A10(void* p, const char* n); ~CC_00218A10() { vt = D_00850390; CSDLIB_RCPtrAbs_Construct2((Ob*)this, 0); } };
extern "C" void func_00514070(char* self) {
    const char* arr[4] = { D_00815D98[0], D_00815DB0[0], D_00815DC8[0], D_00815DE0[0] };
    for (u32 i = 0; i < 4; i++) {
        CC_00218A10 o(self + 0x6B0, arr[i]);
        V2 a = func_002825F0(func_002864C0((Ob*)&CC_00287870(func_002864C0((Ob*)&o), D_00816738)));
        V2 b = func_002825F0(func_002864C0((Ob*)&CC_00287870(func_002864C0((Ob*)&o), D_00816740)));
        func_00343CA0(*(void**)(self + 0x6C8), *(s32*)(self + 0xAC + i * 4), a.x, a.y);
        { s32 id = *(volatile s32*)(self + 0xAC + i * 4); func_00343E10(*(void* volatile*)(self + 0x6C8), id, b.x - a.x); }
        { s32 id = *(volatile s32*)(self + 0xAC + i * 4); func_00343F60(*(void* volatile*)(self + 0x6C8), id, b.y - a.y); }
        { s32 id = *(volatile s32*)(self + 0xAC + i * 4); func_003449F0(*(void* volatile*)(self + 0x6C8), id, 3); }
        { s32 id = *(volatile s32*)(self + 0xAC + i * 4); func_003462C0(*(void* volatile*)(self + 0x6C8), id, 1, -1); }
    }
    func_003462C0(*(void**)(self + 0x6C8), *(s32*)(self + 0xBC), 0, -1);
    func_003462C0(*(void**)(self + 0x6C8), *(s32*)(self + 0xC0), 0, -1);
    func_003462C0(*(void**)(self + 0x6C8), *(s32*)(self + 0xC4), 0, -1);
    func_003462C0(*(void**)(self + 0x6C8), *(s32*)(self + 0xC8), 0, -1);
    func_003462C0(*(void**)(self + 0x6C8), *(s32*)(self + 0xCC), 0, -1);
    func_003400B0(*(void**)(self + 0x6C8));
}
