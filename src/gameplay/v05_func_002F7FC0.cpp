#include "common.h"
class CD_000FD0C0 { public: char b[0x1C]; s32 n; char b2[0x10]; CD_000FD0C0(const CD_000FD0C0&); ~CD_000FD0C0(); };
struct E { char pad[8]; const char* name; char pad2[8]; void* v; };
struct R { s32 a, b; f32 f0, f1, f2, f3, f4, f5; f32 q[2]; f32 r[2]; f32 t[2]; f32 f12; };
struct S { s32 x0; char pad[0x1C - 4]; void* vt1C; char p20[0x48 - 0x20]; void* vt48; u8 b4C; char p4D[3]; char m50[0xC]; void* vt5C;
    char m60[0x250 * 4]; s32 x9A0, x9A4, x9A8, x9AC, x9B0, x9B4, x9B8, x9BC; char m9C0[4]; R r; char mA00[0x60]; char mA60[0x1270 - 0xA60];
    char m1270[0x137C - 0x1270]; s32 x137C[4]; char p138C[4]; s32 x1390, x1394, x1398; char m139C[4]; };
extern "C" void TObject_Construct(S* s, void* a);
extern "C" void CMessageActor_Construct(void* p);
extern "C" char D_00853D30[], D_00853D60[], D_0084A2C0[];
extern "C" void func_001F94C0(void* p);
extern "C" void __construct_array(void* p, void (*a)(), void (*b)(), int c, int d);
extern "C" void func_002F95B0();
extern "C" void CVector_Destruct58();
extern "C" void func_00363C60(void* p);
extern "C" void func_002FA150(void* p);
extern "C" void CNutsBattleField_Construct(void* p);
extern "C" void func_002FACD0(void* p);
extern "C" void func_002FB070(void* p);
extern "C" void DisplayerBase_Construct2(void* p);
extern "C" s32 D_008718A8;
extern "C" char D_0087C7C0[];
extern "C" char* D_00872D88;
extern "C" s8 D_00872D50;
extern "C" char D_00885E80[];
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct(void* p);
extern "C" void* __register_global_object(void* o, void* d, void* n);
extern "C" void func_00109F00(void* g, int n, void* p);
extern "C" S* D_008732D0;
extern "C" void func_002F9BE0(void* p, int i);
extern "C" char* D_00872CE8;
extern "C" CD_000FD0C0 func_000FE1A0(void* p);
extern "C" E* func_000FDA10(CD_000FD0C0* t, int i);
extern "C" u32 func_00681AF0(const char* s);
extern "C" int func_00681DD8(const char* a, const char* b, u32 n);
extern "C" char D_007D1A08[];
extern "C" void func_002A3540(void* p, void* v);
extern "C" R* func_002FABE0(void* p, int n);
extern "C" void func_002F8970(S* s);
extern "C" void func_002F93E0(S* s);
extern "C" void func_002F9380(S* s);
extern "C" S* CVector_Construct51(S* s, void* a1) {
    TObject_Construct(s, a1);
    CMessageActor_Construct(s->p20);
    s->vt1C = D_00853D30;
    s->vt48 = D_00853D60;
    s->b4C = 0;
    s->vt5C = D_0084A2C0;
    func_001F94C0(s->m50);
    __construct_array(s->m60, func_002F95B0, CVector_Destruct58, 0x250, 4);
    func_00363C60(s->m9C0);
    func_002FA150(&s->r);
    CNutsBattleField_Construct(s->mA00);
    func_002FACD0(s->mA60);
    func_002FB070(s->m1270);
    DisplayerBase_Construct2(s->m139C);
    s->x0 = D_008718A8;
    void* p = s;
    if (s) p = s->p20;
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            __register_global_object(D_0087C7C0, (void*)CMessageManager_Destruct, D_00885E80);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    func_00109F00(D_00872D88, 1, p);
    D_008732D0 = s;
    for (int i = 0; i < 4; i++) func_002F9BE0(s->m60 + i * 0x250, i);
    s->x9A0 = 0; s->x9A4 = 0; s->x9BC = 0; s->x9A8 = 0; s->x9AC = 0;
    s->x1390 = 0; s->x1394 = 0; s->x1398 = 0; s->x9B4 = 0;
    CD_000FD0C0 a = func_000FE1A0(D_00872CE8 + 0xCC);
    CD_000FD0C0 b = func_000FE1A0(func_000FDA10(&a, 5));
    s32 n = b.n;
    for (int j = 15; j < n; j++) {
        const char* nm = func_000FDA10(&b, j)->name;
        if (!func_00681DD8(nm, D_007D1A08, func_00681AF0(D_007D1A08))) func_002A3540(s->mA00, func_000FDA10(&b, j)->v);
    }
    s->x9B0 = 0;
    s->r = *func_002FABE0(s->mA00, 0);
    s->x9B8 = 0;
    func_002F8970(s);
    func_002F93E0(s);
    func_002F9380(s);
    for (int k = 0; k < 4; k++) s->x137C[k] = 0;
    return s;
}
/* CVector_Construct51 was func_002F7FC0 (address 0x002F7FC0); evidence: analysis/naming/names.csv */
