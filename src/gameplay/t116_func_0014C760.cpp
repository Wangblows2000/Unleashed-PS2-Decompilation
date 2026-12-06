#include "common.h"
class C_0084B1E0 {
public:
    C_0084B1E0() { _uiRef = 0; _weakref = 0; }
    virtual ~C_0084B1E0();
    u32 _uiRef;
    void* _weakref;
    virtual void Release();
};
union OV { f32 f; C_0084B1E0* r; void* p; };
struct ObjPtr {
    u32 _type; OV _unVal;
    ObjPtr() { _type = 0x01000001; _unVal.p = 0; }
    ObjPtr& operator=(const ObjPtr& o) {
        u32 tOld = _type; OV vOld = _unVal;
        _unVal = o._unVal; _type = o._type;
        if (_type & 0x08000000) _unVal.r->_uiRef++;
        if ((tOld & 0x08000000) && (--vOld.r->_uiRef == 0)) vOld.r->Release();
        return *this;
    }
};
struct Vec3 { void* v; u32 n; u32 a; Vec3() : v(0), n(0), a(0) {} };
struct H2 { s16 a, b; H2() : a(0), b(0) {} };
extern "C" ObjPtr D_00872DC0;
extern "C" void func_00149E70(void*, void*);
class SQCollectable : public C_0084B1E0 {
public:
    SQCollectable() {}
    void* _next; void* _prev; void* _ss0;
    virtual void Release();
    virtual void Mark();
};
class C_0084B220 : public SQCollectable {
public:
    C_0084B220(char* ss);
    virtual void Release();
    Vec3 _stack; Vec3 _vargs; int x30; int x34;
    ObjPtr _root; ObjPtr _lasterror; ObjPtr _errorhandler; ObjPtr _debughook; ObjPtr _temp;
    int x60, x64, x68;
    Vec3 _calls;
    void* ci; void* _foreignptr; char* _sharedstate; int _nnativecalls; int _suspended; int _suspended_root; int _suspended_target; int _suspended_traps;
    H2 h98;
};
C_0084B220::C_0084B220(char* ss) {
    _sharedstate = ss;
    _suspended = 0;
    _suspended_target = -1;
    _suspended_root = 0;
    _suspended_traps = -1;
    _foreignptr = 0;
    _nnativecalls = 0;
    _lasterror = D_00872DC0;
    _errorhandler = D_00872DC0;
    _debughook = D_00872DC0;
    ci = 0;
    _next = 0; _prev = 0; _sharedstate = ss;
    func_00149E70(ss + 0x3C, this);
}
