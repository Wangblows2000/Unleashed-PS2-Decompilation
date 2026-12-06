#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_00307EC0(void*);
extern "C" void func_00307F00();
extern "C" void func_00307FF0(void*);
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_004A3370(void*, int, int);
extern "C" void func_004CA960();
extern "C" void func_00215B80(int);
class CD_TObject { public: char pad[0x1C]; virtual ~CD_TObject(); };
struct CD_000E2C20 { char pad[0x124]; ~CD_000E2C20(); };
struct CD_DisplayerBase { char pad[0x38]; ~CD_DisplayerBase(); };
struct CD_000FD0C0 { char pad[0x2C]; ~CD_000FD0C0(); };
struct CD_SquirrelObject { char pad[0x14]; ~CD_SquirrelObject(); };
struct CD_000D2760 { char pad[0xC]; ~CD_000D2760(); };
struct CD_004A0F60 { char pad[0x40]; ~CD_004A0F60(); };
struct CD_004A3D40 { char pad[0x10]; ~CD_004A3D40(); };
struct SgA { int a, b; };
extern SgA D_00872D74;
extern s8 D_00872D70;
extern SgA* D_00873314;
extern char D_008982B0[];
class TCredit : public CD_TObject {
public:
    CD_000E2C20 m20;
    CD_DisplayerBase m144;
    CD_000FD0C0 m17C;
    CD_SquirrelObject m1A8;
    CD_000D2760 m1BC;
    CD_SquirrelObject m1C8;
    char g2[0x1C - 0x14];
    CD_SquirrelObject m1E4;
    char g3[0x18 - 0x14];
    CD_000D2760 m1FC;
    char g4[0x14 - 0xC];
    CD_SquirrelObject m210;
    CD_SquirrelObject m224;
    char g5[0x28 - 0x14];
    CD_SquirrelObject m24C;
    char g6[0x18 - 0x14];
    CD_004A0F60 m264[6];
    CD_000D2760 m3E4;
    CD_004A3D40 m3F0;
    virtual ~TCredit();
    void operator delete(void* p) { func_000D6BF0(p); }
};
TCredit::~TCredit() {
    if (*((u8*)this + 0x1B4)) {
        if (!D_00873314) {
            if (!D_00872D70) {
                func_00307EC0(&D_00872D74);
                func_00539F80(&D_00872D74, func_00307F00, D_008982B0);
                D_00872D70 = 1;
            }
            D_00873314 = &D_00872D74;
        }
        func_00307FF0(D_00873314);
    }
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 3; j++) func_004A3370(this, i, j);
    func_004CA960();
    func_00215B80(1);
}
