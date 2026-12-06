#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
struct T62A3 { f32 v[3]; };
struct T62Nm { const char* s; T62Nm(const char* p) : s(p) {} };
extern "C" T62A3 D_0075E440;
extern "C" char D_007CDB38[];
class CMessageProcess_MessageCallBase {
public:
    CMessageProcess_MessageCallBase() {}
    virtual void v0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class CMessageProcess_CMessageCallImp_CPlayer2DNormalCameraNew_Message_MsgSetCamera2DParam : public CMessageProcess_MessageCallBase {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    CMessageProcess_CMessageCallImp_CPlayer2DNormalCameraNew_Message_MsgSetCamera2DParam(T62A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
extern "C" void func_0010C250(void* p, T62Nm n, CMessageProcess_MessageCallBase* o);
extern "C" void func_002B0C50(void* self, void* p) {
    T62Nm n(D_007CDB38);
    func_0010C250(p, n, new CMessageProcess_CMessageCallImp_CPlayer2DNormalCameraNew_Message_MsgSetCamera2DParam(D_0075E440));
}
