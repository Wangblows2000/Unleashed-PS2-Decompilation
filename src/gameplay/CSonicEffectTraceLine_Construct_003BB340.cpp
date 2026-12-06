#include "common.h"
extern "C" {
void TMainTask_Construct(void* p);
void TMainTask_Destruct();
void func_000D2F60(void* p);
void func_000D2F90();
void func_00539F80(void* p, void* a, void* b);
void* func_000E5540(void* p, int n);
void* func_000D3110(void* p, int n);
void* func_000D6BD0(unsigned int n);
void* Heap_Alloc(int n, int a, int b, int c);
void func_001F94C0(void* p);
}
void* operator new(unsigned int n);
extern u8 D_00877120[]; extern u8 D_00891020[];
extern void* D_00872CD8; extern s8 D_00872C48;
extern u8 D_008771D0[]; extern u8 D_00891030[];
extern void* D_00872C64; extern s8 D_00872C54;
extern u32 D_00871D14; extern u32 D_00871D18; extern s32 D_008734B0;
extern char D_00761B00[];
static inline void* get1() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00891020);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
static inline void* get3() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_00891030);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
class CVector { public: f32 x, y, z; virtual ~CVector(); CVector() { func_001F94C0(this); } };
struct S30 { char pad[0x10]; CVector v; };
struct Q { char pad[0x24]; void* f24; char pad2[8]; };
struct T16 { char b[16]; };
class CC_TObject { public: char pad0[4]; u16 f4; char pad[0x16]; virtual void v0(); CC_TObject(void* r); };
class CParticleState : public CC_TObject { public: s32 f20; CParticleState(void* r, s32 a) : CC_TObject(r) { f20 = a; f4 |= 8; } };
class CC_DisplayerBase { public: char pad[0x2C]; CC_DisplayerBase(void* o, void* r, char* d); };
class CC_003BC5A0 { public: char pad[0x10]; CC_003BC5A0(u32 n); };
class CSonicEffectTraceLine : public CParticleState {
public:
    char f24[0xC];
    S30 m30;
    char f50[4];
    T16* f54;
    char f58[8];
    Q* f60;
    T16* f64;
    void* f68;
    u8 f6C;
    CC_DisplayerBase* f70;
    CC_003BC5A0 m74;
    virtual void v0();
    CSonicEffectTraceLine(s32 a);
};
CSonicEffectTraceLine::CSonicEffectTraceLine(s32 a) : CParticleState(func_000E5540(get1(), 0x11), a), f60(0), f64(0), f6C(0), f70(0), m74(D_00871D14) {
    if (!f70) {
        f70 = new CC_DisplayerBase(this, func_000D3110(get3(), 5), D_00761B00);
    }
    f60 = (Q*)Heap_Alloc(D_00871D14 * 0x30, 0, 0, 0);
    f64 = (T16*)Heap_Alloc((D_00871D14 + 1) * D_00871D18 * 16, 0, 0, 0);
    u32 i;
    for (i = 0; i < D_00871D14; i++) {
        f60[i].f24 = f64 + i * D_00871D18;
    }
    f54 = f64 + i * D_00871D18;
    f68 = Heap_Alloc(D_008734B0 * 16, 0, 0, 0);
}
/* CSonicEffectTraceLine_Construct was func_003BB340 (address 0x003BB340); evidence: analysis/naming/names.csv */
