#include "common.h"
struct T {
    void func_002347F0();
    void func_002349A0();
    void func_00234AB0();
    void func_00234A60();
};
typedef void (T::*PM)();
class CMessageProcess_MessageCallBase {
public:
    virtual ~CMessageProcess_MessageCallBase();
};
class CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathDistance : public CMessageProcess_MessageCallBase {
public:
    PM pm;
    u8 b;
    s32 unk14;
    CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathDistance(PM p) : pm(p), b(1) {}
    virtual ~CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathDistance();
};
class CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathController : public CMessageProcess_MessageCallBase {
public:
    PM pm;
    u8 b;
    s32 unk14;
    CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathController(PM p) : pm(p), b(1) {}
    virtual ~CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathController();
};
class CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathPosFrom1DPos : public CMessageProcess_MessageCallBase {
public:
    PM pm;
    u8 b;
    s32 unk14;
    CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathPosFrom1DPos(PM p) : pm(p), b(1) {}
    virtual ~CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathPosFrom1DPos();
};
class CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetMaxPathLength : public CMessageProcess_MessageCallBase {
public:
    PM pm;
    u8 b;
    s32 unk14;
    CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetMaxPathLength(PM p) : pm(p), b(1) {}
    virtual ~CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetMaxPathLength();
};
struct Name {
    const char* s;
    Name(const char* p) : s(p) {}
};
extern "C" {
extern char D_007B1CD8[];
extern char D_007C6BF8[];
extern char D_007C6DE8[];
extern char D_007C6E28[];
void func_0010C250(void*, Name, CMessageProcess_MessageCallBase*);
}
extern "C" void CObjHangPath_BuildMessageTable(void* self, void* r) {
    func_0010C250(r, Name(D_007B1CD8), new CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathDistance(&T::func_002347F0));
    func_0010C250(r, Name(D_007C6BF8), new CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathController(&T::func_002349A0));
    func_0010C250(r, Name(D_007C6DE8), new CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetPathPosFrom1DPos(&T::func_00234AB0));
    func_0010C250(r, Name(D_007C6E28), new CMessageProcess_CMessageCallImp_CObjHangPath_Message_MsgGetMaxPathLength(&T::func_00234A60));
}
/* CObjHangPath_BuildMessageTable was func_00233E80 (address 0x00233E80); evidence: analysis/naming/names.csv */
