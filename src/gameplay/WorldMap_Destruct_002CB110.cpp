#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_001ECED0(s32);
extern "C" void func_002A6A30();
extern "C" void func_001FF550();
extern s32 D_00872F48;
class CD_TObject { public: char pad[0x1C]; virtual ~CD_TObject(); };
struct CD_00276DE0 { char pad[0x3C]; ~CD_00276DE0(); };
struct CD_0030A500 { char pad[0x4]; ~CD_0030A500(); };
struct CD_SquirrelObject { char pad[0x40]; ~CD_SquirrelObject(); };
struct CD_CSDLIB_RCPtr_CSDLIB_CTexList { char pad[0x18]; ~CD_CSDLIB_RCPtr_CSDLIB_CTexList(); };
struct CD_DisplayerBase { char pad[0x2C]; ~CD_DisplayerBase(); };
struct CD_002C75F0 { char pad[0xC]; ~CD_002C75F0(); };
struct CD_002C7590 { char pad[0x1C]; ~CD_002C7590(); };
struct CD_000D2760 { char pad[0xC]; ~CD_000D2760(); };
struct CD_002C7530 { char pad[0xC]; ~CD_002C7530(); };
struct CD_002C74C0 { char pad[0x10]; ~CD_002C74C0(); };
struct CD_0031B510 { char pad[0x4]; ~CD_0031B510(); };
struct CD_00305810 { char pad[0x8]; ~CD_00305810(); };
struct CD_002E1CD0 { char pad[0x4]; ~CD_002E1CD0(); };
struct Inner {
    s32 f0;
    CD_00276DE0 m4;
    CD_0030A500 m40;
    CD_SquirrelObject m44;
    CD_CSDLIB_RCPtr_CSDLIB_CTexList m84;
    CD_DisplayerBase m9C;
    CD_002C75F0 mC8;
    CD_002C7590 mD4;
    CD_000D2760 mF0;
    CD_002C7530 mFC;
    CD_002C74C0 m108;
    CD_000D2760 m118;
    s32 p124;
    CD_0031B510 m128;
    CD_00305810 m12C;
    CD_002E1CD0 m134;
    void operator delete(void* p) { func_000D6BF0(p); }
};
class WorldMap : public CD_TObject {
public:
    Inner* p20;
    virtual ~WorldMap();
    void operator delete(void* p) { func_000D6BF0(p); }
};
WorldMap::~WorldMap() {
    delete p20;
    func_001ECED0(D_00872F48);
    func_002A6A30();
    func_001FF550();
}
