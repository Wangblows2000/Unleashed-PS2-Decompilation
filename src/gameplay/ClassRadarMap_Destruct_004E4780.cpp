#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_003D7B40(void*);
extern "C" void func_000DA210(void*);
extern "C" s32 D_008739A0;
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class CD_TObject { public: char pad[0x1C]; virtual ~CD_TObject(); };
struct CD_DisplayerBase { char pad[0x284]; ~CD_DisplayerBase(); };
struct CD_NNModel { char pad[0x20]; ~CD_NNModel(); };
struct CD_NNTexList { char pad[0x18]; ~CD_NNTexList(); };
class ClassRadarMap : public CD_TObject {
public:
    CD_DisplayerBase m20;
    CD_NNModel a, b, c, d;
    CD_NNTexList e, f;
    char pad354[0xC];
    CVector v360, v370;
    virtual ~ClassRadarMap();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
ClassRadarMap::~ClassRadarMap() {
    func_003D7B40(&a);
    func_003D7B40(&b);
    func_003D7B40(&c);
    func_000DA210(&e);
    func_000DA210(&f);
    D_008739A0 = 0;
}
