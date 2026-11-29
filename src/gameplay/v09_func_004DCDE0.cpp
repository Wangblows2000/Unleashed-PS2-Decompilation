#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_000D6BF0(void* p);
struct V4 { f32 x, y, z, w; };
class C_0084ACF0 {
public:
    C_0084ACF0() {}
    virtual ~C_0084ACF0() {}
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class C_0085CC50 : public C_0084ACF0 { public: V4 held; C_0085CC50(const V4& v) : held(v) {} virtual ~C_0085CC50() {} };
class C_0084C4A0 : public C_0084ACF0 { public: f32 held; C_0084C4A0(const f32& v) : held(v) {} virtual ~C_0084C4A0() {} };
struct Any {
    C_0084ACF0* content;
    Any(const V4& v) : content(new C_0085CC50(v)) {}
    Any(const f32& v) : content(new C_0084C4A0(v)) {}
    ~Any() { delete content; }
    void swap(Any& o) { C_0084ACF0* t = content; content = o.content; o.content = t; }
    Any& operator=(const V4& v) { Any(v).swap(*this); return *this; }
    Any& operator=(const f32& v) { Any(v).swap(*this); return *this; }
};
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
typedef CO_000DCC90_000D2760 Str;
struct Node { char pad[0xC]; Any val; };
extern "C" Node* func_001761D0(void* map, const Str& k);
struct Map { Any& operator[](const Str& k) { return func_001761D0(this, k)->val; } };
struct P {
    char pad0[0x28]; Map map; char pad1[0x188 - 0x29];
    V4 shake; char pad2[0x1AC - 0x198];
    f32 backX; f32 backY; f32 backZ; f32 backX2; f32 backY2; f32 backZ2; f32 look; f32 toPl; f32 camPos;
};
extern "C" P* func_00164070(void*);
extern "C" s32 func_0016E260(void*);
extern "C" void func_0018A3D0(void*, f32, f32);
extern "C" void func_0016E760(void*, const Str&);
extern "C" const char D_00805738[];
extern "C" const char D_00805748[];
extern "C" const char D_00805750[];
extern "C" const char D_00805758[];
extern "C" const char D_00805760[];
extern "C" const char D_00805770[];
extern "C" const char D_00805780[];
extern "C" const char D_00805790[];
extern "C" const char D_008057A0[];
extern "C" const char D_008057B8[];
extern "C" const char* D_008727AC;
extern "C" void func_004DCDE0(void* s) {
    void* c = func_00164070(func_00164070(s));
    if (!func_0016E260(c)) return;
    func_0018A3D0(c, 1.0f, -1.0f);
    func_00164070(s)->map[Str(D_00805738)] = func_00164070(s)->shake;
    func_00164070(s)->map[Str(D_00805748)] = func_00164070(s)->backX;
    func_00164070(s)->map[Str(D_00805750)] = func_00164070(s)->backZ;
    func_00164070(s)->map[Str(D_00805758)] = func_00164070(s)->backY;
    func_00164070(s)->map[Str(D_00805760)] = func_00164070(s)->backX2;
    func_00164070(s)->map[Str(D_00805770)] = func_00164070(s)->backY2;
    func_00164070(s)->map[Str(D_00805780)] = func_00164070(s)->backZ2;
    func_00164070(s)->map[Str(D_00805790)] = func_00164070(s)->look;
    func_00164070(s)->map[Str(D_008057A0)] = func_00164070(s)->toPl;
    func_00164070(s)->map[Str(D_008057B8)] = func_00164070(s)->camPos;
    func_0016E760(c, Str(D_008727AC));
}
