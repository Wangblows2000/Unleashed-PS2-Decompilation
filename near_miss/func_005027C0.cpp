// near miss: 23/41, float copy from D_008A4618 uses separate lui per load
#include "common.h"
struct V3 {
    f32 x, y, z;
    void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
};
struct CAnalysisPad {
    char pad0[0x110];
    void* vt;
    char pad114[0x140 - 0x114];
    char buf140[0x100];
    char buf240[0x20];
    V3 v260;
    s32 w26C;
    char pad270[4];
    s32 w274;
    s32 w278;
    s32 w27C;
    u8 b280;
    char pad281[3];
    char buf284[0xC];
};
extern "C" char D_0085D620[];
extern "C" V3 D_008A4618;
extern "C" void CAnalysisPadBase_Construct(CAnalysisPad*);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_00503000(CAnalysisPad*);
extern "C" CAnalysisPad* CAnalysisPad_Construct(CAnalysisPad* p) {
    CAnalysisPadBase_Construct(p);
    p->vt = D_0085D620;
    const V3& s = D_008A4618;
    p->v260.set(s.x, s.y, s.z);
    p->w26C = 0;
    p->w274 = 0;
    p->w278 = 0;
    p->w27C = 0;
    p->b280 = 0;
    func_0067ECC8(p->buf140, 0, 0x100);
    func_0067ECC8(p->buf240, 0, 0x20);
    func_0067ECC8(p->buf284, 0, 0xC);
    func_00503000(p);
    return p;
}
/* CAnalysisPad_Construct was func_005027C0 (address 0x005027C0); evidence: analysis/naming/names.csv */
