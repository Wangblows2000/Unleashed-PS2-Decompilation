// Record-layout rule probe (tests/audit/recdiff/run.py, docs/ABI_AUDIT.md section 14): one record per layout class,
// compiled by mwccps2 (original text) and by GCC after the gamelink rewrites (mwabi, W64, long64, mode(TI), tailpad).
#include "common.h"
// bit-field allocation order and straddling
struct BF1 { unsigned a : 3; unsigned b : 5; unsigned c : 24; };
struct BF2 { unsigned a : 30; unsigned b : 4; };
struct BF3 { char c; unsigned a : 12; };
struct BF4 { char c; unsigned a : 20; unsigned b : 20; };
struct BF5 { short s; unsigned a : 20; };
struct BF6 { unsigned short a : 9; unsigned short b : 9; };
struct BF7 { u64 a : 40; u64 b : 30; };
struct BF8 { int a : 4; char b; };
struct BF9 { unsigned char a : 4; unsigned char b : 4; unsigned char c : 4; };
struct BF10 { bool f : 1; int x : 3; };
enum EB { EB0, EB1 };
struct BF11 { EB e : 2; int y : 6; };
struct BF12 { s64 a : 4; int b; };
struct BF13 { char c; u64 a : 60; };
// enum underlying size
enum E1 { A1 };
enum E2 { A2 = 0x7FFFFFFF };
struct SE { char c; E1 e; char d; E2 e2; };
// empty bases
struct Emp {};
struct Emp2 {};
struct DE : Emp { int x; };
struct DE2 : Emp, Emp2 { int x; };
struct DE3 : Emp { Emp e; int x; };
struct DE4 : Emp { char c; };
// multiple bases, non-POD bases with tail padding
struct MA { int a; char c; MA(); };
struct MB { short b; MB(); };
struct MD : MA, MB { char d; };
struct MC { char c; MC(); };
struct ME : MA, MC { char d; };
// polymorphic (mwabi __mwvp), derived polymorphic
struct V1 { int a; virtual void f(); };
struct V2 : V1 { char c; virtual void g(); };
struct V3 { s64 x; virtual void h(); int y; };
struct V4 : V3 { char z; };
// 64-bit / 128-bit members
struct W1 { char c; s64 x; };
struct W2 { char c; f64 d; };
struct W3 { int a; long l; int b; };
struct W4 { char c; double d; };
struct W5 { char c; long long q; };
typedef int q128 __attribute__((mode(TI)));
struct Q1 { char c; q128 q; };
struct Q2 { int a; Q1 inner; };
// pack / packed
#pragma pack(push, 1)
struct PK1 { char c; int i; short s; };
#pragma pack(pop)
struct PK2 { char c; int i; } __attribute__((packed));
struct PK3 { char c; PK2 p; int j; };
// zero-length arrays (GCC extension used by decomp padding structs)
struct ZL { char x[0]; };
struct ZT { int n; char d[0]; };
struct ZM { ZL z; int k; };
// member-level packed (Squirrel SQObject glue form) and pack(1) of a single 64-bit member (h6 form)
struct PK4 { int p; u64 b __attribute__((packed)); };
struct PK5 { int p; u64 b __attribute__((packed)); } __attribute__((packed));
#pragma pack(push, 1)
struct PK6 { s64 v; };
#pragma pack(pop)
struct PK7 { char c; PK6 x; };
struct PK8 { char c; PK5 y; };
// plain #pragma pack(N): honoured by both compilers
#pragma pack(1)
struct PA { char c; int i; };
#pragma pack()
#pragma pack(2)
struct PB { char c; int i; };
#pragma pack()
struct PC { char c; int i; } __attribute__((__packed__));
// base-type alignment and size: x at alignof(T), record size from sizeof(T) (long double, pointers to member,
// bool, enums, 128-bit, empty / polymorphic / bit-field records)
struct S1 { char c; };
struct SPM { int a; void f(); };
#pragma enumsalwaysint off
enum ESM { ESM0, ESM1 };
#pragma enumsalwaysint reset
struct AB { char c; bool x; };
struct AS { char c; short x; };
struct AI { char c; int x; };
struct AL { char c; long x; };
struct ALL { char c; long long x; };
struct AF { char c; float x; };
struct AD { char c; double x; };
struct ALD { char c; long double x; };
struct ALDS { long double a[3]; };
struct AE { char c; E1 x; };
struct AES { char c; ESM x; char d; };
struct AP { char c; void* x; };
struct APM { char c; void (SPM::*x)(); };
struct APD { char c; int SPM::*x; };
struct AQ { char c; q128 x; };
struct AS1 { char c; S1 x; };
struct AEm { char c; Emp x; };
struct ABF { char c; BF1 x; };
struct AV { char c; V1 x; };
struct AWX { char c; W1 x; };
// 64-bit template arguments: GCC drops the aligned(8) of the s64 / f64 typedefs in a template argument (T = long long /
// double, 4-aligned on SH-4); MW: 8-aligned
template<class T> struct TPA { char c; T a; };
struct TPU { TPA<s64> x; TPA<f64> y; TPA<int> z; };
