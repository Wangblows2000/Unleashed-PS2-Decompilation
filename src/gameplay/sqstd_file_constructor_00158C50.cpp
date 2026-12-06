#include "common.h"
typedef void* HSQUIRRELVM;
extern "C" char D_007ACA60[];
extern "C" char D_007ACA80[];
extern "C" char D_007ACA90[];
extern "C" u32 func_00119080(HSQUIRRELVM v, s32 idx);
extern "C" s32 sq_getstring(HSQUIRRELVM v, s32 idx, const char** s);
extern "C" void* func_00159620(const char* name, const char* mode);
extern "C" s32 sq_throwerror(HSQUIRRELVM v, const char* err);
extern "C" s32 func_00119840(HSQUIRRELVM v, s32 idx, void** p);
extern "C" s32 sq_setinstanceup(HSQUIRRELVM v, s32 idx, void* p);
extern "C" void sq_setreleasehook(HSQUIRRELVM v, s32 idx, s32 (*hook)(void*, s32));
extern "C" s32 func_00158BA0(void* p, s32 size);
extern "C" void* func_000D6BD0(u32 n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class SQStream {
public:
    virtual s32 Read(void* buffer, s32 size) = 0;
    virtual s32 Write(void* buffer, s32 size) = 0;
    virtual s32 Flush() = 0;
    virtual s32 Tell() = 0;
    virtual s32 Len() = 0;
    virtual s32 Seek(s32 offset, s32 origin) = 0;
    virtual bool IsValid() = 0;
    virtual bool EOS() = 0;
};
class SQFile : public SQStream {
public:
    SQFile(void* file, bool owns) { _handle = file; _owns = owns; }
    virtual ~SQFile();
    s32 Read(void* buffer, s32 size);
    s32 Write(void* buffer, s32 size);
    s32 Flush();
    s32 Tell();
    s32 Len();
    s32 Seek(s32 offset, s32 origin);
    bool IsValid();
    bool EOS();
    void operator delete(void* p);
    void* _handle;
    bool _owns;
};
extern "C" s32 sqstd_file_constructor(HSQUIRRELVM v) {
    const char* filename;
    const char* mode;
    bool owns = true;
    SQFile* f;
    void* newf;
    if (func_00119080(v, 2) == 0x08000010 && func_00119080(v, 3) == 0x08000010) {
        sq_getstring(v, 2, &filename);
        sq_getstring(v, 3, &mode);
        newf = func_00159620(filename, mode);
        if (!newf) return sq_throwerror(v, D_007ACA60);
    } else if (func_00119080(v, 2) == 0x00000800) {
        owns = !(func_00119080(v, 3) == 0x01000001);
        func_00119840(v, 2, &newf);
    } else {
        return sq_throwerror(v, D_007ACA80);
    }
    f = new SQFile(newf, owns);
    if (sq_setinstanceup(v, 1, f) < 0) {
        delete f;
        return sq_throwerror(v, D_007ACA90);
    }
    sq_setreleasehook(v, 1, func_00158BA0);
    return 0;
}
/* sqstd_file_constructor was func_00158C50 (address 0x00158C50); evidence: analysis/naming/names.csv */
