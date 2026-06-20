/*
 * libmxhost_cpp.cpp — C++ shim that exports the 230 mangled symbols that
 * C++-compiled MATLAB MEX files resolve at dlopen time.
 *
 * Three layers:
 *   1. 96 matrix::detail::noninlined::mx_array_api::* forwarders
 *   2. 4 mxArray_tag member functions
 *   3. ~130 stubs for toolbox-internal / interpreter-coupled symbols
 *
 * Do NOT modify libmxhost.c — this file only forwards / wraps.
 */

#include <cstring>
#include <cstdlib>
#include <cstdint>
#include <string>
#include <memory>
#include <vector>
#include <span>
#include <typeinfo>
#include <cctype>

/* ── Enums ────────────────────────────────────────────────────────────────── */

enum mxComplexity { mxREAL = 0, mxCOMPLEX = 1 };

enum mxClassID {
    mxUNKNOWN_CLASS  = 0,
    mxCELL_CLASS     = 1,
    mxSTRUCT_CLASS   = 2,
    mxLOGICAL_CLASS  = 3,
    mxCHAR_CLASS     = 4,
    mxVOID_CLASS     = 5,
    mxDOUBLE_CLASS   = 6,
    mxSINGLE_CLASS   = 7,
    mxINT8_CLASS     = 8,
    mxUINT8_CLASS    = 9,
    mxINT16_CLASS    = 10,
    mxUINT16_CLASS   = 11,
    mxINT32_CLASS    = 12,
    mxUINT32_CLASS   = 13,
    mxINT64_CLASS    = 14,
    mxUINT64_CLASS   = 15,
    mxFUNCTION_CLASS = 16
};

enum mxVariableScope { mxLOCAL_SCOPE = 0, mxGLOBAL_SCOPE = 1 };
enum mxErrorMessage  { mxERR_UNKNOWN = 0 };

/* ── Forward declarations of opaque/incomplete types ─────────────────────── */

/* fl::i18n::converter — used in matrix::get_string and matrix::create overloads */
namespace fl { namespace i18n {
template<typename T, typename U> struct converter {};
}} /* fl::i18n */

/* foundation types — used in matrix::detail::do_legacy_mx_error */
namespace foundation { namespace core { namespace except {
struct IUserException {};
}}} /* foundation::core::except */

namespace foundation { namespace msg_svc { namespace exchange {
struct IDType {};
}}} /* foundation::msg_svc::exchange */

/* resource_core types — used in mxWarningMsgId (extra symbol c_beautifier.mexa64 needs) */
namespace resource_core {
struct BaseMsgID {};
} /* resource_core */

/* cppcompat span — used in do_create_cell / do_create_numeric overloads */
namespace cppcompat { namespace detail { namespace span {
template<typename T, std::size_t Extent = std::dynamic_extent>
struct span {
    T* _data;
    std::size_t _size;
    span() : _data(nullptr), _size(0) {}
    span(T* d, std::size_t s) : _data(d), _size(s) {}
    T* data() const { return _data; }
    std::size_t size() const { return _size; }
};
}}} /* cppcompat::detail::span */

/* mwboost */
namespace mwboost {
/* First template arg is explicit; rest are a pack — matches the mangled symbol
 * produced by MATLAB's variant<T, J...> definition. */
template<typename T, typename... Rest> struct variant {};
/* shared_ptr must be a real struct (not alias) so mangling says mwboost::shared_ptr,
 * not std::shared_ptr, when used as template argument. */
template<typename T> struct shared_ptr {
    T* _p = nullptr;
    shared_ptr() = default;
    explicit shared_ptr(T* p) : _p(p) {}
};
} /* mwboost */

/* slsv types */
namespace slsv {
namespace details {
struct undefined_variant_member {};
} /* details */
using undefined_variant_member = details::undefined_variant_member;
template<typename T> struct WrapArguments {};
} /* slsv */

/* String-related stubs */
struct slsvString {};
struct ConvertibleToMxArray {};
struct ConvertibleFromMxArray {};
struct ConstConvertibleFromMxArray {};
struct CharInterfaceHandleMode {};

template<typename T> struct StrictType { using type = T; };

/* ── mxArray_tag — data-member-free struct ───────────────────────────────── */

struct mxArray_tag {
    int _complete_opaque_dimensions() const;
    int _get_class_id_non_trivial() const;
    int get_number_of_struct_fields() const;
    const char** get_struct_field_names() const;
};

/* ── extern "C" declarations of all C host functions ─────────────────────── */

extern "C" {

/* creation */
void* mxCreateDoubleMatrix(std::size_t m, std::size_t n, int complex_flag);
void* mxCreateDoubleScalar(double v);
void* mxCreateNumericMatrix(std::size_t m, std::size_t n, int classid, int complex_flag);
void* mxCreateNumericArray(std::size_t ndim, const std::size_t* dims, int classid, int complex_flag);
void* mxCreateLogicalMatrix(std::size_t m, std::size_t n);
void* mxCreateLogicalArray(std::size_t ndim, const std::size_t* dims);
void* mxCreateLogicalScalar(int val);
void* mxCreateSparse(std::size_t m, std::size_t n, std::size_t nzmax, int complex_flag);
void* mxCreateSparseLogicalMatrix(std::size_t m, std::size_t n, std::size_t nzmax);
void* mxCreateStructMatrix(std::size_t m, std::size_t n, int nfields, const char** fieldnames);
void* mxCreateStructArray(std::size_t ndim, const std::size_t* dims, int nfields, const char** fieldnames);
void* mxCreateCellMatrix(std::size_t m, std::size_t n);
void* mxCreateCellArray(std::size_t ndim, const std::size_t* dims);
void* mxCreateCharArray(std::size_t ndim, const std::size_t* dims);
void* mxCreateString(const char* str);
void* mxCreateCharMatrixFromStrings(std::size_t m, const char** strs);
void* mxCreateUninitNumericMatrix(std::size_t m, std::size_t n, int classid, int complex_flag);
void* mxCreateUninitNumericArray(std::size_t ndim, const std::size_t* dims, int classid, int complex_flag);

/* lifecycle */
void  mxDestroyArray(void* pa);
void* mxDuplicateArray(void* pa);

/* memory */
void* mxMalloc(std::size_t n);
void* mxCalloc(std::size_t n, std::size_t esz);
void* mxRealloc(void* ptr, std::size_t n);
void  mxFree(void* ptr);

/* dimension accessors */
std::size_t        mxGetM(const void* pa);
std::size_t        mxGetN(const void* pa);
std::size_t        mxGetNumberOfElements(const void* pa);
std::size_t        mxGetNumberOfDimensions(const void* pa);
const std::size_t* mxGetDimensions(const void* pa);
int                mxSetDimensions(void* pa, const std::size_t* dims, std::size_t ndim);
void               mxSetM(void* pa, std::size_t m);
void               mxSetN(void* pa, std::size_t n);
std::size_t        mxGetElementSize(const void* pa);
std::size_t        mxCalcSingleSubscript(const void* pa, std::size_t nsubs, const std::size_t* subs);

/* type queries */
int         mxGetClassID(const void* pa);
const char* mxGetClassName(const void* pa);
int         mxIsDouble(const void* pa);
int         mxIsSingle(const void* pa);
int         mxIsInt8(const void* pa);
int         mxIsInt16(const void* pa);
int         mxIsInt32(const void* pa);
int         mxIsInt64(const void* pa);
int         mxIsUint8(const void* pa);
int         mxIsUint16(const void* pa);
int         mxIsUint32(const void* pa);
int         mxIsUint64(const void* pa);
int         mxIsLogical(const void* pa);
int         mxIsComplex(const void* pa);
int         mxIsSparse(const void* pa);
int         mxIsNumeric(const void* pa);
int         mxIsStruct(const void* pa);
int         mxIsChar(const void* pa);
int         mxIsCell(const void* pa);
int         mxIsEmpty(const void* pa);
int         mxIsScalar(const void* pa);
int         mxIsClass(const void* pa, const char* classname);
int         mxIsFunctionHandle(const void* pa);
int         mxIsObject(const void* pa);
int         mxIsOpaque(const void* pa);
int         mxIsLogicalScalar(const void* pa);
int         mxIsLogicalScalarTrue(const void* pa);
int         mxIsFinite(double v);
int         mxIsInf(double v);
int         mxIsNaN(double v);

/* scalar / data accessors */
double    mxGetScalar(const void* pa);
void*     mxGetData(const void* pa);
void*     mxGetImagData(const void* pa);
double*   mxGetPr(const void* pa);
double*   mxGetPi(const void* pa);
uint8_t*  mxGetLogicals(const void* pa);
uint16_t* mxGetChars(void* pa);
uint8_t*  mxGetUint8s(const void* pa);
uint32_t* mxGetUint32s(const void* pa);
uint64_t* mxGetUint64s(const void* pa);
int32_t*  mxGetInt32s(const void* pa);
void*     mxGetComplexSingles(const void* pa);
double*   mxGetComplexDoubles(const void* pa);

/* string */
int   mxGetString(const void* pa, char* buf, std::size_t buflen);
char* mxArrayToString(const void* pa);
char* mxArrayToUTF8String(const void* pa);

/* sparse */
std::size_t  mxGetNzmax(const void* pa);
std::size_t* mxGetIr(const void* pa);
std::size_t* mxGetJc(const void* pa);
void         mxSetIr(void* pa, std::size_t* ptr);
void         mxSetJc(void* pa, std::size_t* ptr);
void         mxSetNzmax(void* pa, std::size_t nzmax);

/* cell */
void* mxGetCell(const void* pa, std::size_t index);
void  mxSetCell(void* pa, std::size_t index, void* value);

/* struct */
int         mxGetNumberOfFields(const void* pa);
const char* mxGetFieldNameByNumber(const void* pa, int n);
int         mxGetFieldNumber(const void* pa, const char* name);
void*       mxGetField(const void* pa, std::size_t index, const char* fieldname);
void        mxSetField(void* pa, std::size_t index, const char* fieldname, void* value);
void*       mxGetFieldByNumber(const void* pa, std::size_t index, int fieldnum);
void        mxSetFieldByNumber(void* pa, std::size_t index, int fieldnum, void* value);
int         mxAddField(void* pa, const char* fieldname);
void        mxRemoveField(void* pa, int fieldnum);

/* mutators */
void mxSetData(void* pa, void* ptr);
void mxSetPr(void* pa, double* ptr);
void mxSetPi(void* pa, double* ptr);
void mxSetImagData(void* pa, void* ptr);
int  mxSetClassName(void* pa, const char* classname);

/* special values */
double mxGetEps(void);
double mxGetInf(void);
double mxGetNaN(void);

/* mex callbacks */
void mexErrMsgIdAndTxt(const char* id, const char* fmt, ...);
void mexWarnMsgIdAndTxt(const char* id, const char* fmt, ...);

} /* extern "C" */

/* ── Stub raise helper ────────────────────────────────────────────────────── */

[[noreturn]] static void _stub_raise(const char* name) {
    ::mexErrMsgIdAndTxt("LibMx:notImplemented", "stub not implemented: %s", name);
    std::abort(); /* unreachable — mexErrMsgIdAndTxt longjmps */
}

/* ── matrix::detail::mxDestroy_deleter — needed before unique_ptr uses ───── */

namespace matrix { namespace detail {
struct mxDestroy_deleter {
    void operator()(const mxArray_tag* pa) const;
};
}} /* matrix::detail */

/* Defined out-of-line to ensure the symbol appears in the export table */
void matrix::detail::mxDestroy_deleter::operator()(const mxArray_tag* pa) const {
    ::mxDestroyArray((void*)pa);
}

/* ── TMxArrayDeleter ─────────────────────────────────────────────────────── */

struct TMxArrayDeleter {
    void destroy(mxArray_tag* pa);
    /* Allow use as unique_ptr deleter */
    void operator()(mxArray_tag* pa) const {
        ::mxDestroyArray((void*)pa);
    }
};

void TMxArrayDeleter::destroy(mxArray_tag* pa) {
    ::mxDestroyArray((void*)pa);
}

/* ── 1. matrix::detail::noninlined::mx_array_api::* forwarders ─────────── */

namespace matrix { namespace detail { namespace noninlined { namespace mx_array_api {

mxArray_tag* mxCreateDoubleMatrix(std::size_t m, std::size_t n, mxComplexity c) {
    return (mxArray_tag*)::mxCreateDoubleMatrix(m, n, (int)c);
}

mxArray_tag* mxCreateDoubleScalar(double v) {
    return (mxArray_tag*)::mxCreateDoubleScalar(v);
}

mxArray_tag* mxCreateNumericMatrix(std::size_t m, std::size_t n, mxClassID cls, mxComplexity c) {
    return (mxArray_tag*)::mxCreateNumericMatrix(m, n, (int)cls, (int)c);
}

mxArray_tag* mxCreateNumericArray(std::size_t ndim, const std::size_t* dims, mxClassID cls, mxComplexity c) {
    return (mxArray_tag*)::mxCreateNumericArray(ndim, dims, (int)cls, (int)c);
}

/* Note: spec says (unsigned long, unsigned long*, ...) — non-const pointer; cast is safe */
mxArray_tag* mxCreateUninitNumericArray(std::size_t ndim, std::size_t* dims, mxClassID cls, mxComplexity c) {
    return (mxArray_tag*)::mxCreateUninitNumericArray(ndim, (const std::size_t*)dims, (int)cls, (int)c);
}

mxArray_tag* mxCreateUninitNumericMatrix(std::size_t m, std::size_t n, mxClassID cls, int complex_flag) {
    return (mxArray_tag*)::mxCreateUninitNumericMatrix(m, n, (int)cls, complex_flag);
}

mxArray_tag* mxCreateLogicalMatrix(std::size_t m, std::size_t n) {
    return (mxArray_tag*)::mxCreateLogicalMatrix(m, n);
}

mxArray_tag* mxCreateLogicalArray(std::size_t ndim, const std::size_t* dims) {
    return (mxArray_tag*)::mxCreateLogicalArray(ndim, dims);
}

mxArray_tag* mxCreateLogicalScalar(bool val) {
    return (mxArray_tag*)::mxCreateLogicalScalar((int)val);
}

mxArray_tag* mxCreateSparse(std::size_t m, std::size_t n, std::size_t nzmax, mxComplexity c) {
    return (mxArray_tag*)::mxCreateSparse(m, n, nzmax, (int)c);
}

mxArray_tag* mxCreateStructMatrix(std::size_t m, std::size_t n, int nfields, const char** fieldnames) {
    return (mxArray_tag*)::mxCreateStructMatrix(m, n, nfields, fieldnames);
}

mxArray_tag* mxCreateStructArray(std::size_t ndim, const std::size_t* dims, int nfields, const char** fieldnames) {
    return (mxArray_tag*)::mxCreateStructArray(ndim, dims, nfields, fieldnames);
}

mxArray_tag* mxCreateCellMatrix(std::size_t m, std::size_t n) {
    return (mxArray_tag*)::mxCreateCellMatrix(m, n);
}

mxArray_tag* mxCreateCellArray(std::size_t ndim, const std::size_t* dims) {
    return (mxArray_tag*)::mxCreateCellArray(ndim, dims);
}

mxArray_tag* mxCreateCharArray(std::size_t ndim, const std::size_t* dims) {
    return (mxArray_tag*)::mxCreateCharArray(ndim, dims);
}

mxArray_tag* mxCreateString(const char* str) {
    return (mxArray_tag*)::mxCreateString(str);
}

mxArray_tag* mxCreateStringFromNChars(const char* str, std::size_t n) {
    if (!str) return (mxArray_tag*)::mxCreateString("");
    char* buf = (char*)::mxMalloc(n + 1);
    std::memcpy(buf, str, n);
    buf[n] = '\0';
    mxArray_tag* r = (mxArray_tag*)::mxCreateString(buf);
    ::mxFree(buf);
    return r;
}

mxArray_tag* mxCreateString_UTF16(const char16_t* str) {
    if (!str) return (mxArray_tag*)::mxCreateString("");
    std::size_t len = 0;
    while (str[len]) len++;
    char* buf = (char*)::mxMalloc(len + 1);
    for (std::size_t i = 0; i < len; i++) buf[i] = (char)(str[i] & 0x7f);
    buf[len] = '\0';
    mxArray_tag* r = (mxArray_tag*)::mxCreateString(buf);
    ::mxFree(buf);
    return r;
}

mxArray_tag* mxCreateStringFromNChars_UTF16(const char16_t* str, std::size_t n) {
    if (!str) return (mxArray_tag*)::mxCreateString("");
    char* buf = (char*)::mxMalloc(n + 1);
    for (std::size_t i = 0; i < n; i++) buf[i] = (char)(str[i] & 0x7f);
    buf[n] = '\0';
    mxArray_tag* r = (mxArray_tag*)::mxCreateString(buf);
    ::mxFree(buf);
    return r;
}

mxArray_tag* mxCreateString_UTF8(const char* str) {
    return (mxArray_tag*)::mxCreateString(str);
}

/* char8_t variant (C++20 distinct type) */
mxArray_tag* mxCreateString_UTF8(const char8_t* str) {
    return (mxArray_tag*)::mxCreateString((const char*)str);
}

/* unsigned char variant */
mxArray_tag* mxCreateString_UTF8(const unsigned char* str) {
    return (mxArray_tag*)::mxCreateString((const char*)str);
}

mxArray_tag* mxCreateCharMatrixFromStrings(std::size_t m, const char** strs) {
    return (mxArray_tag*)::mxCreateCharMatrixFromStrings(m, strs);
}

mxArray_tag* mxCreateNumericScalar(mxClassID cls, mxComplexity c) {
    std::size_t dims[2] = {1, 1};
    return (mxArray_tag*)::mxCreateNumericArray(2, dims, (int)cls, (int)c);
}

mxArray_tag* mxCreateSharedDataCopy(const mxArray_tag* pa) {
    return (mxArray_tag*)::mxDuplicateArray((void*)pa);
}

mxArray_tag* mxCreateSkeletonCopy(const mxArray_tag* pa, mxComplexity /*c*/) {
    return (mxArray_tag*)::mxDuplicateArray((void*)pa);
}

mxArray_tag* mxCreateDeepCopy(const mxArray_tag* pa) {
    return (mxArray_tag*)::mxDuplicateArray((void*)pa);
}

void mxDestroyArray(mxArray_tag* pa) {
    ::mxDestroyArray((void*)pa);
}

mxArray_tag* mxDuplicateArray(const mxArray_tag* pa) {
    return (mxArray_tag*)::mxDuplicateArray((void*)pa);
}

/* memory */
void* mxMalloc(std::size_t n)                 { return ::mxMalloc(n); }
void* mxCalloc(std::size_t n, std::size_t esz){ return ::mxCalloc(n, esz); }
void* mxRealloc(void* ptr, std::size_t n)     { return ::mxRealloc(ptr, n); }
void  mxFree(void* ptr)                       { ::mxFree(ptr); }
/* Ex variants */
void* mxMallocEx(std::size_t n)                 { return ::mxMalloc(n); }
void* mxCallocEx(std::size_t n, std::size_t esz){ return ::mxCalloc(n, esz); }
void* mxReallocEx(void* ptr, std::size_t n)     { return ::mxRealloc(ptr, n); }
void  mxFreeEx(void* ptr)                       { ::mxFree(ptr); }
/* Checked variants */
void* mxMallocExCheck(std::size_t n)                 { return ::mxMalloc(n); }
void* mxCallocExCheck(std::size_t n, std::size_t esz){ return ::mxCalloc(n, esz); }

/* dimension accessors */
std::size_t mxGetM(const mxArray_tag* pa)  { return ::mxGetM((void*)pa); }
std::size_t mxGetN(const mxArray_tag* pa)  { return ::mxGetN((void*)pa); }
std::size_t mxGetElementSize(const mxArray_tag* pa) { return ::mxGetElementSize((void*)pa); }
std::size_t mxCalcSingleSubscript(const mxArray_tag* pa, std::size_t nsubs, const std::size_t* subs) {
    return ::mxCalcSingleSubscript((void*)pa, nsubs, subs);
}
void mxSetM(mxArray_tag* pa, std::size_t m) { ::mxSetM((void*)pa, m); }
void mxSetN(mxArray_tag* pa, std::size_t n) { ::mxSetN((void*)pa, n); }
int  mxSetDimensions(mxArray_tag* pa, const std::size_t* dims, std::size_t ndim) {
    return ::mxSetDimensions((void*)pa, dims, ndim);
}

/* type queries */
const char* mxGetClassName(const mxArray_tag* pa) { return ::mxGetClassName((void*)pa); }
int         mxIsEmpty(const mxArray_tag* pa)      { return ::mxIsEmpty((void*)pa); }
int         mxIsScalar(const mxArray_tag* pa)     { return ::mxIsScalar((void*)pa); }
int         mxIsClass(const mxArray_tag* pa, const char* c) { return ::mxIsClass((void*)pa, c); }
int         mxIsA(const mxArray_tag* pa, const char* c)     { return ::mxIsClass((void*)pa, c); }
int         mxIsFinite(double v)                  { return ::mxIsFinite(v); }
int         mxIsInf(double v)                     { return ::mxIsInf(v); }
int         mxIsNaN(double v)                     { return ::mxIsNaN(v); }
int         mxIsLogicalScalar(const mxArray_tag* pa)     { return ::mxIsLogicalScalar((void*)pa); }
int         mxIsLogicalScalarTrue(const mxArray_tag* pa) { return ::mxIsLogicalScalarTrue((void*)pa); }
void        mxMustBe(const mxArray_tag* pa, mxClassID cls) {
    if (::mxGetClassID((void*)pa) != (int)cls)
        ::mexErrMsgIdAndTxt("LibMx:wrongClass", "mxMustBe: wrong class");
}
int mxIsValidMatName(const char* name) {
    if (!name || !*name) return 0;
    if (!std::isalpha((unsigned char)name[0]) && name[0] != '_') return 0;
    for (const char* p = name + 1; *p; p++)
        if (!std::isalnum((unsigned char)*p) && *p != '_') return 0;
    return 1;
}
int mxIsIntScalar(const mxArray_tag* pa) {
    int cid = ::mxGetClassID((void*)pa);
    return (::mxIsScalar((void*)pa) && cid >= mxINT8_CLASS && cid <= mxUINT64_CLASS) ? 1 : 0;
}

/* scalar / data accessors */
double   mxGetScalar(const mxArray_tag* pa)    { return ::mxGetScalar((void*)pa); }
int      mxGetScalarInt(const mxArray_tag* pa) { return (int)::mxGetScalar((void*)pa); }
void     mxSetData(mxArray_tag* pa, void* ptr) { ::mxSetData((void*)pa, ptr); }
void     mxSetData(mxArray_tag* pa, void* ptr, void (*deleter)(void*) noexcept) {
    (void)deleter;
    ::mxSetData((void*)pa, ptr);
}
void     mxSetPr(mxArray_tag* pa, double* ptr) { ::mxSetPr((void*)pa, ptr); }
unsigned char* mxGetLogicals(const mxArray_tag* pa) { return ::mxGetLogicals((void*)pa); }

/* string */
char*     mxArrayToString(const mxArray_tag* pa)     { return ::mxArrayToString((void*)pa); }
char*     mxArrayToString_UTF8(const mxArray_tag* pa){ return ::mxArrayToUTF8String((void*)pa); }
char16_t* mxArrayToString_UTF16(const mxArray_tag* pa) {
    if (!pa) return nullptr;
    std::size_t n = ::mxGetNumberOfElements((void*)pa);
    uint16_t* chars = ::mxGetChars((void*)pa);
    char16_t* buf = (char16_t*)::mxMalloc((n + 1) * sizeof(char16_t));
    if (chars)
        for (std::size_t i = 0; i < n; i++) buf[i] = (char16_t)chars[i];
    else
        for (std::size_t i = 0; i < n; i++) buf[i] = u'\0';
    buf[n] = u'\0';
    return buf;
}
char* mxArray2String(const mxArray_tag* pa)          { return ::mxArrayToString((void*)pa); }

std::string mxArrayToStdString(const mxArray_tag* pa) {
    char* s = ::mxArrayToString((void*)pa);
    std::string r = s ? std::string(s) : std::string();
    ::mxFree(s);
    return r;
}
std::string mxArrayToUTF8StdString(const mxArray_tag* pa) {
    return mxArrayToStdString(pa);
}

namespace deprecated {
int mxGetString(const mxArray_tag* pa, char* buf, std::size_t buflen) {
    return ::mxGetString((void*)pa, buf, buflen);
}
} /* deprecated */

/* cell */
mxArray_tag* mxGetCell(const mxArray_tag* pa, std::size_t index) {
    return (mxArray_tag*)::mxGetCell((void*)pa, index);
}
void mxSetCell(mxArray_tag* pa, std::size_t index, mxArray_tag* val) {
    ::mxSetCell((void*)pa, index, (void*)val);
}
void mxReplaceCell(mxArray_tag* pa, std::size_t index, mxArray_tag* val) {
    ::mxSetCell((void*)pa, index, (void*)val);
}

/* struct */
mxArray_tag* mxGetField(const mxArray_tag* pa, std::size_t idx, const char* name) {
    return (mxArray_tag*)::mxGetField((void*)pa, idx, name);
}
int  mxGetFieldNumber(const mxArray_tag* pa, const char* name) {
    return ::mxGetFieldNumber((void*)pa, name);
}
int  mxAddField(mxArray_tag* pa, const char* name) {
    return ::mxAddField((void*)pa, name);
}
void mxSetField(mxArray_tag* pa, std::size_t idx, const char* name, mxArray_tag* val) {
    ::mxSetField((void*)pa, idx, name, (void*)val);
}
mxArray_tag* mxGetFieldByNumber(const mxArray_tag* pa, std::size_t idx, int fnum) {
    return (mxArray_tag*)::mxGetFieldByNumber((void*)pa, idx, fnum);
}
void mxSetFieldByNumber(mxArray_tag* pa, std::size_t idx, int fnum, mxArray_tag* val) {
    ::mxSetFieldByNumber((void*)pa, idx, fnum, (void*)val);
}

/* property (object) — requires interpreter */
mxArray_tag* mxGetProperty(const mxArray_tag* /*pa*/, std::size_t /*idx*/, const char* /*name*/) {
    _stub_raise("mxGetProperty");
}
mxArray_tag* mxGetPropertyShared(const mxArray_tag* /*pa*/, std::size_t /*idx*/, const char* /*name*/) {
    _stub_raise("mxGetPropertyShared");
}

/* special values */
double mxGetEps() { return ::mxGetEps(); }
double mxGetInf() { return ::mxGetInf(); }
double mxGetNaN() { return ::mxGetNaN(); }

/* misc */
void mxSetArrayScope(mxArray_tag* /*pa*/, mxVariableScope /*scope*/) {}
void mxDeflateComplexToReal(mxArray_tag* /*pa*/) {}
void mxInflateRealToComplex(mxArray_tag* /*pa*/) {}
void mxFreeImagIfZero(mxArray_tag* /*pa*/) {}

void mxInvokeFunctionHandle(mxArray_tag* /*fh*/, int /*nlhs*/, mxArray_tag** /*plhs*/,
                              int /*nrhs*/, mxArray_tag** /*prhs*/) {
    _stub_raise("mxInvokeFunctionHandle");
}

mxArray_tag* mxSerialize(const mxArray_tag* /*pa*/) { _stub_raise("mxSerialize"); }
mxArray_tag* mxSerializeEx(const mxArray_tag* /*pa*/, unsigned short /*flags*/) { _stub_raise("mxSerializeEx"); }
mxArray_tag* mxDeserialize(const void* /*buf*/, std::size_t /*nbytes*/) { _stub_raise("mxDeserialize"); }
mxArray_tag* mxTranspose(const mxArray_tag* /*pa*/) { _stub_raise("mxTranspose"); }

void mxCheckMN(std::size_t /*m*/, std::size_t /*n*/, std::size_t /*max*/) {}

int mxTxtCmp(const mxArray_tag* pa, const char* s) {
    char buf[4096];
    if (::mxGetString((void*)pa, buf, sizeof(buf)) != 0) return -1;
    return std::strcmp(buf, s);
}

void mxErrMsgIdAndTxt(const char* id, const char* fmt, ...) {
    _stub_raise("mxErrMsgIdAndTxt");
}
void mxErrMsg(mxErrorMessage /*code*/) { _stub_raise("mxErrMsg"); }
void mxWarningMsgIdAndTxt(const char* id, const char* fmt, ...) {
    ::mexWarnMsgIdAndTxt(id, fmt);
}

}}}} /* matrix::detail::noninlined::mx_array_api */

/* ── 2. mxArray_tag member functions ────────────────────────────────────── */

int mxArray_tag::_complete_opaque_dimensions() const { return 0; }

int mxArray_tag::_get_class_id_non_trivial() const {
    return ::mxGetClassID((void*)this);
}

int mxArray_tag::get_number_of_struct_fields() const {
    return ::mxGetNumberOfFields((void*)this);
}

const char** mxArray_tag::get_struct_field_names() const {
    return nullptr;
}

/* ── 3. matrix:: namespace (outside noninlined) ──────────────────────────── */

namespace matrix {

/* Error mode */
enum ErrorMode { ERRMODEDEFAULT = 0 };

void destroyArray(mxArray_tag* a) { ::mxDestroyArray((void*)a); }

void      setErrorMode(ErrorMode /*mode*/) {}
ErrorMode getErrorMode() { return ERRMODEDEFAULT; }

mxArray_tag* from_matlab(mxArray_tag* const& a) { return a; }

mxArray_tag* to_matlab(std::unique_ptr<mxArray_tag, matrix::detail::mxDestroy_deleter> p) {
    return p.release();
}

int copy_string(char* buf, std::size_t len, const mxArray_tag* a) {
    return ::mxGetString((void*)a, buf, len);
}

std::string get_string(const mxArray_tag* a) {
    char buf[65536];
    if (::mxGetString((void*)a, buf, sizeof(buf)) != 0) return {};
    return std::string(buf);
}

std::string get_string(const mxArray_tag* a, const fl::i18n::converter<char, char16_t>& /*conv*/) {
    return get_string(a);
}

std::u16string get_ustring(const mxArray_tag* a) {
    if (!a) return {};
    std::size_t n = ::mxGetNumberOfElements((void*)a);
    uint16_t* chars = ::mxGetChars((void*)a);
    std::u16string r;
    r.resize(n);
    for (std::size_t i = 0; i < n; i++)
        r[i] = chars ? (char16_t)chars[i] : u'\0';
    return r;
}

std::vector<std::u16string> get_ustring_array(const mxArray_tag* /*a*/) {
    return {};
}

mxArray_tag* create(const char* str, std::size_t n) {
    return matrix::detail::noninlined::mx_array_api::mxCreateStringFromNChars(str, n);
}

mxArray_tag* create(const char16_t* str, std::size_t n) {
    return matrix::detail::noninlined::mx_array_api::mxCreateStringFromNChars_UTF16(str, n);
}

mxArray_tag* create(const wchar_t* str, std::size_t n) {
    if (!str) return (mxArray_tag*)::mxCreateString("");
    char* buf = (char*)::mxMalloc(n + 1);
    for (std::size_t i = 0; i < n; i++) buf[i] = (char)(str[i] & 0x7f);
    buf[n] = '\0';
    mxArray_tag* r = (mxArray_tag*)::mxCreateString(buf);
    ::mxFree(buf);
    return r;
}

mxArray_tag* create(const char* str, std::size_t n, const fl::i18n::converter<char16_t, char>& /*conv*/) {
    return matrix::detail::noninlined::mx_array_api::mxCreateStringFromNChars(str, n);
}

namespace detail {

mxArray_tag* deep_copy(const mxArray_tag* a) {
    return (mxArray_tag*)::mxDuplicateArray((void*)a);
}

mxArray_tag* do_deep_copy(const mxArray_tag* a) {
    return (mxArray_tag*)::mxDuplicateArray((void*)a);
}

mxArray_tag* create_cell(std::size_t m, std::size_t n) {
    return (mxArray_tag*)::mxCreateCellMatrix(m, n);
}

mxArray_tag* create_struct(std::size_t m, std::size_t n, int nfields, const char** fieldnames) {
    return (mxArray_tag*)::mxCreateStructMatrix(m, n, nfields, fieldnames);
}

mxArray_tag* create_numeric(std::size_t ndim, const std::size_t* dims, mxClassID cls,
                              mxComplexity cpx, int /*flags*/, const mxArray_tag** /*proto*/) {
    return (mxArray_tag*)::mxCreateNumericArray(ndim, dims, (int)cls, (int)cpx);
}

mxArray_tag* create_numeric(std::size_t m, std::size_t n, mxClassID cls,
                              mxComplexity cpx, int /*flags*/, const mxArray_tag** /*proto*/) {
    return (mxArray_tag*)::mxCreateNumericMatrix(m, n, (int)cls, (int)cpx);
}

/* std::span overloads */
mxArray_tag* do_create_cell(std::span<const std::size_t, std::dynamic_extent> dims) {
    if (dims.size() == 2)
        return (mxArray_tag*)::mxCreateCellMatrix(dims[0], dims[1]);
    return (mxArray_tag*)::mxCreateCellArray(dims.size(), dims.data());
}

mxArray_tag* do_create_cell(cppcompat::detail::span::span<const std::size_t, std::dynamic_extent> dims) {
    return (mxArray_tag*)::mxCreateCellArray(dims.size(), dims.data());
}

mxArray_tag* do_create_numeric(std::span<const std::size_t, std::dynamic_extent> dims,
                                mxClassID cls, mxComplexity cpx) {
    return (mxArray_tag*)::mxCreateNumericArray(dims.size(), dims.data(), (int)cls, (int)cpx);
}

mxArray_tag* do_create_numeric(cppcompat::detail::span::span<const std::size_t, std::dynamic_extent> dims,
                                mxClassID cls, mxComplexity cpx) {
    return (mxArray_tag*)::mxCreateNumericArray(dims.size(), dims.data(), (int)cls, (int)cpx);
}

mxArray_tag* do_create_uninitnumeric(std::span<const std::size_t, std::dynamic_extent> dims,
                                      mxClassID cls, mxComplexity cpx) {
    return (mxArray_tag*)::mxCreateUninitNumericArray(dims.size(), dims.data(), (int)cls, (int)cpx);
}

[[noreturn]] void char_exception_dispatcher() {
    ::mexErrMsgIdAndTxt("LibMx:charError", "char conversion error");
    std::abort();
}

void get_mxchar_ptr_and_len(const mxArray_tag* a, char16_t*& ptr) {
    ptr = (char16_t*)::mxGetChars((void*)a);
}

[[noreturn]] void rejectInvalidClassId(mxClassID /*cls*/) {
    ::mexErrMsgIdAndTxt("LibMx:invalidClass", "invalid class ID");
    std::abort();
}
[[noreturn]] void rejectArrayShape(const mxArray_tag* /*a*/, const std::type_info& /*ti*/) {
    ::mexErrMsgIdAndTxt("LibMx:badArrayShape", "array shape mismatch");
    std::abort();
}
[[noreturn]] void rejectClassId(const std::type_info& /*ti*/, mxClassID /*cls*/) {
    ::mexErrMsgIdAndTxt("LibMx:classIdMismatch", "class ID mismatch");
    std::abort();
}

[[noreturn]] void error_minrhs() {
    ::mexErrMsgIdAndTxt("LibMx:minrhs", "not enough input arguments");
    std::abort();
}
[[noreturn]] void error_maxrhs() {
    ::mexErrMsgIdAndTxt("LibMx:maxrhs", "too many input arguments");
    std::abort();
}
[[noreturn]] void error_maxlhs() {
    ::mexErrMsgIdAndTxt("LibMx:maxlhs", "too many output arguments");
    std::abort();
}

[[noreturn]] void do_legacy_mx_error(const foundation::core::except::IUserException& /*ex*/) {
    ::mexErrMsgIdAndTxt("LibMx:legacyError", "legacy mx error");
    std::abort();
}

} /* detail */

/* MexFunctionGuard — out-of-line ctor/dtor so they appear in the symbol table */
struct MexFunctionGuard {
    MexFunctionGuard(int nlhs, mxArray_tag** plhs, int nrhs, mxArray_tag** prhs);
    ~MexFunctionGuard();
};

} /* matrix */

matrix::MexFunctionGuard::MexFunctionGuard(int /*nlhs*/, mxArray_tag** /*plhs*/,
                                             int /*nrhs*/, mxArray_tag** /*prhs*/) {}
matrix::MexFunctionGuard::~MexFunctionGuard() {}

/* ── slsv / slsvFEVAL_NoThrow ────────────────────────────────────────────── */

/* slsvFEVAL_NoThrow — simple C-style variant */
void slsvFEVAL_NoThrow(int /*nlhs*/, mxArray_tag** /*plhs*/, int /*nrhs*/, mxArray_tag** /*prhs*/,
                        const char* /*fn*/, bool /*throw_on_err*/,
                        std::unique_ptr<mxArray_tag, TMxArrayDeleter>* /*trap*/) {
    _stub_raise("slsvFEVAL_NoThrow");
}

/* slsvFEVAL_NoThrow — complex WrapArguments variant
 * The exact mangled symbol depends on all the template types being in scope. */
void slsvFEVAL_NoThrow(
    const std::string& /*fn*/,
    const slsv::WrapArguments<mwboost::variant<
        StrictType<bool>, StrictType<signed char>, StrictType<unsigned char>,
        StrictType<short>, StrictType<unsigned short>, StrictType<int>,
        StrictType<unsigned int>, StrictType<long>, StrictType<unsigned long>,
        StrictType<float>, StrictType<double>,
        std::string, const char*,
        std::u16string, const char16_t*,
        const slsvString&, const ConvertibleToMxArray&,
        const std::unique_ptr<mxArray_tag, matrix::detail::mxDestroy_deleter>&,
        slsv::undefined_variant_member>>& /*in*/,
    const slsv::WrapArguments<mwboost::variant<
        bool&, signed char&, unsigned char&, short&, unsigned short&,
        int&, unsigned int&, long&, unsigned long&, float&, double&,
        std::string&, std::u16string&,
        slsvString&, ConvertibleFromMxArray&, const ConstConvertibleFromMxArray&,
        std::unique_ptr<mxArray_tag, matrix::detail::mxDestroy_deleter>&,
        slsv::undefined_variant_member>>& /*out*/) {
    _stub_raise("slsvFEVAL_NoThrow(WrapArguments)");
}

/* slsv string helpers */
std::string slsvGetStdStringFromStringObject(const mxArray_tag* a,
                                              const CharInterfaceHandleMode& /*mode*/) {
    char buf[65536];
    if (::mxGetString((void*)a, buf, sizeof(buf)) != 0) return {};
    return std::string(buf);
}

std::u16string slsvGetUStringFromStringObject(const mxArray_tag* a,
                                               const CharInterfaceHandleMode& /*mode*/) {
    return matrix::get_ustring(a);
}

int  slsvMxIsChar(const mxArray_tag* a) { return ::mxIsChar((void*)a); }
void slsvSetLocalScope(mxArray_tag* /*a*/) {}

/* intrusive_ptr helpers */
void intrusive_ptr_add_ref(const mxArray_tag* /*pa*/) {}
void intrusive_ptr_release(const mxArray_tag* pa) {
    ::mxDestroyArray((void*)pa);
}

/* tammex */
namespace tammex {
namespace fcns {
std::string getString(const mxArray_tag* a) {
    char buf[65536];
    if (::mxGetString((void*)a, buf, sizeof(buf)) != 0) return {};
    return std::string(buf);
}
} /* fcns */
struct TMScopedMxArray {
    mxArray_tag* _p = nullptr;
    void reset(mxArray_tag* p);
};
} /* tammex */

void tammex::TMScopedMxArray::reset(mxArray_tag* p) {
    if (_p) ::mxDestroyArray((void*)_p);
    _p = p;
}

/* MathWorks::String */
namespace MathWorks { namespace String {
enum CharTolerance { STRICT = 0, LENIENT = 1 };

int isString(const mxArray_tag* a) { return ::mxIsChar((void*)a); }

/* getString returns char* (not std::string) so no [abi:cxx11] tag in mangling */
char* getString(const mxArray_tag* a) {
    return ::mxArrayToString((void*)a);
}

int isScalarText(const mxArray_tag* a, bool /*strict*/, bool /*allowMissing*/) {
    return ::mxIsChar((void*)a) && ::mxIsScalar((void*)a);
}

int isNonMissingScalarText(const mxArray_tag* a, CharTolerance /*tol*/) {
    return ::mxIsChar((void*)a) && !::mxIsEmpty((void*)a);
}

int getScalarText(const mxArray_tag* a, std::u16string& out, bool /*strict*/) {
    if (!a) return 0;
    out = matrix::get_ustring(a);
    return 1;
}
}} /* MathWorks::String */

/* pmf::call_matlab1 */
namespace pmf {
void call_matlab1(const std::string& /*fn*/,
                   const std::vector<std::unique_ptr<mxArray_tag,
                       matrix::detail::mxDestroy_deleter>>& /*args*/) {
    _stub_raise("pmf::call_matlab1");
}
} /* pmf */

/* sl_observer */
namespace sl_observer {
struct ParametersMapUtil {
    static std::string parseParameters(const mxArray_tag* a);
};
} /* sl_observer */

std::string sl_observer::ParametersMapUtil::parseParameters(const mxArray_tag* /*a*/) {
    return {};
}

/* mxGPUArray stubs */
struct mxGPUArray {
    static mxGPUArray* extractFromInput(const mxArray_tag* pa);
    template<typename T>
    static mxArray_tag* wrapAsOutput(T gpu_ptr);
};

mxGPUArray* mxGPUArray::extractFromInput(const mxArray_tag* /*pa*/) {
    _stub_raise("mxGPUArray::extractFromInput");
}

/* Explicit instantiation for mwboost::shared_ptr<mxGPUArray> — matches the mangled symbol */
template<>
mxArray_tag* mxGPUArray::wrapAsOutput<mwboost::shared_ptr<mxGPUArray>>(mwboost::shared_ptr<mxGPUArray> /*gpu_ptr*/) {
    _stub_raise("mxGPUArray::wrapAsOutput");
}

/* Solver driver stubs */
void nlpSQPdriver(const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*,
                   mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**,
                   mxArray_tag**, mxArray_tag**, mxArray_tag**) {
    _stub_raise("nlpSQPdriver(23in)");
}
void nlpSQPdriver(const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                   const mxArray_tag*,
                   mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**,
                   mxArray_tag**, mxArray_tag**, mxArray_tag**) {
    _stub_raise("nlpSQPdriver(22in)");
}

/* C++ solver/mex stubs — these need C++ mangled names */
void IntLPSolverDriver(const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                        const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                        const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                        const mxArray_tag*, const mxArray_tag*, mxArray_tag**) {
    _stub_raise("IntLPSolverDriver");
}
void LPPredCorrIPdriver(const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                          const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                          const mxArray_tag*, const mxArray_tag*,
                          mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**) {
    _stub_raise("LPPredCorrIPdriver");
}
void QPPredCorrIPdriver(const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                          const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                          const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                          mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**) {
    _stub_raise("QPPredCorrIPdriver");
}
void QPconvexPredCorrIPdriver(const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                                const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                                const mxArray_tag*, const mxArray_tag*,
                                mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**) {
    _stub_raise("QPconvexPredCorrIPdriver");
}
void NullSpaceASdriver(const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                        const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                        const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                        const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                        const mxArray_tag*, const mxArray_tag*, const mxArray_tag*,
                        const mxArray_tag*, const mxArray_tag*,
                        mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**,
                        mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**) {
    _stub_raise("NullSpaceASdriver");
}
void solveSurrogateMinlp(const mxArray_tag*, mxArray_tag**) {
    _stub_raise("solveSurrogateMinlp");
}
void verifyMexSurrogateMinlpInput(const mxArray_tag*) {
    _stub_raise("verifyMexSurrogateMinlpInput");
}
void readMPSfile(mxArray_tag**, const mxArray_tag**) {
    _stub_raise("readMPSfile");
}
void slcg_tlc_mexFunction(int, mxArray_tag**, int, const mxArray_tag**) {
    _stub_raise("slcg_tlc_mexFunction");
}
void sldv_mexFunction(int, mxArray_tag**, int, const mxArray_tag**) {
    _stub_raise("sldv_mexFunction");
}
void slvnv_mexFunction(int, mxArray_tag**, int, const mxArray_tag**) {
    _stub_raise("slvnv_mexFunction");
}
void sltrace_get(int, mxArray_tag**, int, const mxArray_tag**) { _stub_raise("sltrace_get"); }
void sltrace_set(int, mxArray_tag**, int, const mxArray_tag**) { _stub_raise("sltrace_set"); }

/* Namespaced mexFunction stubs */
namespace CGXE { struct CGXEMgr {
    void mexFunction(int nlhs, mxArray_tag** plhs, int nrhs, const mxArray_tag** prhs);
};}

void CGXE::CGXEMgr::mexFunction(int, mxArray_tag**, int, const mxArray_tag**) {
    _stub_raise("CGXE::CGXEMgr::mexFunction");
}

namespace SF {
/* Returns char* (no cxx11 ABI tag in mangled name) */
char* mx2str_write_data(const mxArray_tag* a) {
    return ::mxArrayToString((void*)a);
}
void sf_mexFunction(int, mxArray_tag**, int, const mxArray_tag**) {
    _stub_raise("SF::sf_mexFunction");
}
}

namespace slcc { namespace cov {
void mexGateway(int, mxArray_tag**, int, const mxArray_tag**) {
    _stub_raise("slcc::cov::mexGateway");
}
}}

namespace slvrSysODE {
void setSimState(const mxArray_tag*) { _stub_raise("slvrSysODE::setSimState"); }
}

/* DSPSimCommon / SEASimCommon stubs */
struct SimStruct_tag {};

namespace DSPSimCommon {
void* CreateNewDataPtrFromMxArray(SimStruct_tag*, const mxArray_tag*, const char*, int) {
    _stub_raise("DSPSimCommon::CreateNewDataPtrFromMxArray");
}
double dspGetMxArrayDoubleValueWithMaxAbsVal(const mxArray_tag*) {
    _stub_raise("DSPSimCommon::dspGetMxArrayDoubleValueWithMaxAbsVal");
}
int getDTypeIdFromMxArray(const mxArray_tag*) {
    _stub_raise("DSPSimCommon::getDTypeIdFromMxArray");
}
}

namespace sysobj {
struct SysObjAdaptorSFun {};
}

namespace SEASimCommon {
void* CreateNewDataPtrFromMxArray(sysobj::SysObjAdaptorSFun*, const mxArray_tag*, const char*, int) {
    _stub_raise("SEASimCommon::CreateNewDataPtrFromMxArray");
}
double dspGetMxArrayDoubleValueWithMaxAbsVal(const mxArray_tag*) {
    _stub_raise("SEASimCommon::dspGetMxArrayDoubleValueWithMaxAbsVal");
}
}

/* fxp stubs */
struct fxpArrayProp_tag {};
struct fxpBlockProperties {};
struct fxpDataTypeProp {};
enum fxpPortCategory { FXP_PORT_INPUT = 0, FXP_PORT_OUTPUT = 1 };
namespace scan { enum BLOCK_TYPE { UNKNOWN = 0 }; }

void fxpArrayProp_Set_MxArray(fxpArrayProp_tag*, fxpBlockProperties*, const mxArray_tag*,
                               const fxpDataTypeProp*, const fxpDataTypeProp*, int) {
    _stub_raise("fxpArrayProp_Set_MxArray");
}
void fxpArrayProp_Set_MxArray_wPortDT(fxpArrayProp_tag*, fxpBlockProperties*, const mxArray_tag*,
                                        fxpPortCategory, int) {
    _stub_raise("fxpArrayProp_Set_MxArray_wPortDT");
}
double fxpMxParameterGetFixExp(const mxArray_tag*, const fxpDataTypeProp*, bool) {
    _stub_raise("fxpMxParameterGetFixExp");
}
void fxpNamedBitMaskCastMxArray(fxpBlockProperties*, char*, fxpArrayProp_tag*,
                                  const mxArray_tag*, const char*) {
    _stub_raise("fxpNamedBitMaskCastMxArray");
}
void fxpNamedParameterCastMxArray(fxpBlockProperties*, char*, const fxpDataTypeProp*,
                                    const fxpDataTypeProp*, const mxArray_tag*, const char*) {
    _stub_raise("fxpNamedParameterCastMxArray");
}
void fxpSfnParamCheckRealFiniteDoubleVector(SimStruct_tag*, int, int, const mxArray_tag*) {
    _stub_raise("fxpSfnParamCheckRealFiniteDoubleVector");
}
void fxpSfnParamCheckRealFiniteVector(SimStruct_tag*, int, int, const mxArray_tag*) {
    _stub_raise("fxpSfnParamCheckRealFiniteVector");
}
void fxpSfnParamCheckString(SimStruct_tag*, const mxArray_tag*) {
    _stub_raise("fxpSfnParamCheckString");
}
void fxpSfnParamCheckVector(SimStruct_tag*, int, int, const mxArray_tag*) {
    _stub_raise("fxpSfnParamCheckVector");
}

/* fi */
namespace fi { mxArray_tag* getFiFromMxArray(const mxArray_tag*) { _stub_raise("fi::getFiFromMxArray"); } }

/* HDF5 / Jp2Writer / mat_developer_api / multimedia stubs */
struct HDF5Dataset {
    void* getMemDatatype(int, const mxArray_tag*);
    void  write(const mxArray_tag*);
};
void* HDF5Dataset::getMemDatatype(int, const mxArray_tag*) { _stub_raise("HDF5Dataset::getMemDatatype"); }
void  HDF5Dataset::write(const mxArray_tag*)               { _stub_raise("HDF5Dataset::write"); }

struct Jp2Writer {
    void setComments(const mxArray_tag*);
    void writeRegion(const mxArray_tag*);
};
void Jp2Writer::setComments(const mxArray_tag*) { _stub_raise("Jp2Writer::setComments"); }
void Jp2Writer::writeRegion(const mxArray_tag*) { _stub_raise("Jp2Writer::writeRegion"); }

/* MATFile is a global struct (not inside mat_developer_api), so it mangles as P7MATFile */
struct MATFile {};

namespace mat_developer_api {
int matPutVariable(MATFile* mf, const char* name, const mxArray_tag* pa);
}

int mat_developer_api::matPutVariable(MATFile*, const char*, const mxArray_tag*) {
    _stub_raise("mat_developer_api::matPutVariable");
}

namespace multimedia { namespace common { namespace avfileio {
struct PluginManager {};
namespace mexutils {
void* getPluginForRead(PluginManager*, const mxArray_tag*) {
    _stub_raise("multimedia::common::avfileio::mexutils::getPluginForRead");
}
void* getPluginForWrite(PluginManager*, const mxArray_tag*) {
    _stub_raise("multimedia::common::avfileio::mexutils::getPluginForWrite");
}
}}}}

/* misc C++ stubs */
void inRunLoadObjFunction(mxArray_tag*)         { _stub_raise("inRunLoadObjFunction"); }
void inValidateLoadedObject(mxArray_tag*)        { _stub_raise("inValidateLoadedObject"); }
int  isMatrixAllFinite(const mxArray_tag*)       { _stub_raise("isMatrixAllFinite"); }
int  isMatrixBanded(const mxArray_tag*, std::size_t, std::size_t) { _stub_raise("isMatrixBanded"); }
int  isMatrixBlock11Or22UpperTriangular(const mxArray_tag*) { _stub_raise("isMatrixBlock11Or22UpperTriangular"); }
int  isMatrixUpperHessenberg(const mxArray_tag*) { _stub_raise("isMatrixUpperHessenberg"); }
int  isMatrixUpperTriangular(const mxArray_tag*) { _stub_raise("isMatrixUpperTriangular"); }
void* mxStruct2ptr(const mxArray_tag*)           { _stub_raise("mxStruct2ptr"); }

namespace polyspace { namespace mi { namespace util {
void* mxStruct2ptr(const mxArray_tag*) { _stub_raise("polyspace::mi::util::mxStruct2ptr"); }
}}}

void* ojGetJavaObject(const mxArray_tag*)       { _stub_raise("ojGetJavaObject"); }
mxArray_tag* omGetArrayElement(const mxArray_tag*, std::size_t) { _stub_raise("omGetArrayElement"); }
int omGetCOSClassID(const mxArray_tag*)          { _stub_raise("omGetCOSClassID"); }
std::size_t omGetNumberOfElementsInUnderlyingArray(const mxArray_tag*) {
    _stub_raise("omGetNumberOfElementsInUnderlyingArray");
}
int mfMatrixMult(const mxArray_tag*, const mxArray_tag*, mxArray_tag*) {
    _stub_raise("mfMatrixMult");
}
bool isValidMsgID(SimStruct_tag*, const mxArray_tag*, const mxArray_tag*, scan::BLOCK_TYPE) {
    _stub_raise("isValidMsgID");
}

/* ActiveSet */
namespace activeset {
struct ASOptions {
    ASOptions(const mxArray_tag* pa);
};
}
activeset::ASOptions::ASOptions(const mxArray_tag*) { _stub_raise("activeset::ASOptions"); }

namespace ActiveSet {
void _setIndices(const mxArray_tag*, std::size_t*, std::size_t) {
    _stub_raise("ActiveSet::_setIndices");
}
}

/* cgfe / cxxfe */
namespace cgfe {
namespace c { struct CSessionOptions {}; }
namespace frontend {
struct FrontEndMexUtil {
    static void mxArray2CSessionOptions(const mxArray_tag*, cgfe::c::CSessionOptions*);
};
}}

void cgfe::frontend::FrontEndMexUtil::mxArray2CSessionOptions(
    const mxArray_tag*, cgfe::c::CSessionOptions*) {
    _stub_raise("cgfe::frontend::FrontEndMexUtil::mxArray2CSessionOptions");
}

namespace cxxfe { namespace parser { struct FrontEndOptions {}; }
namespace mi {
struct FrontEndMexUtil {
    static int  isFrontEndOptionsObj(const mxArray_tag*);
    static void mxArray2FrontEndOptionsFromObj(const mxArray_tag*, bool);
    static void mxArray2FrontEndOptions(const mxArray_tag*);
    static void mxArray2FrontEndOptions(const mxArray_tag*, cxxfe::parser::FrontEndOptions*);
};
}}

int  cxxfe::mi::FrontEndMexUtil::isFrontEndOptionsObj(const mxArray_tag*) { return 0; }
void cxxfe::mi::FrontEndMexUtil::mxArray2FrontEndOptionsFromObj(const mxArray_tag*, bool) {
    _stub_raise("cxxfe::mi::FrontEndMexUtil::mxArray2FrontEndOptionsFromObj");
}
void cxxfe::mi::FrontEndMexUtil::mxArray2FrontEndOptions(const mxArray_tag*) {
    _stub_raise("cxxfe::mi::FrontEndMexUtil::mxArray2FrontEndOptions");
}
void cxxfe::mi::FrontEndMexUtil::mxArray2FrontEndOptions(const mxArray_tag*, cxxfe::parser::FrontEndOptions*) {
    _stub_raise("cxxfe::mi::FrontEndMexUtil::mxArray2FrontEndOptions(opts*)");
}

/* codeinstrum */
namespace polyspace { namespace internal { namespace database { struct SqlDb {}; }}}
namespace codeinstrum { namespace internal { namespace runtime {
struct HitsRecorder {
    void getMCDCCombinations(polyspace::internal::database::SqlDb&,
                              const mxArray_tag*, const mxArray_tag*, long);
    void updateConfiguration(const mxArray_tag*);
};
void startDBRecord(const std::string&, const std::string&, const std::string&,
                    const mxArray_tag*);
struct TraceabilityData {
    void getDecisionsInfo(mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**,
                           mxArray_tag**, bool, bool, std::string, bool);
    void getInstrumentationPoints(std::string, mxArray_tag**, mxArray_tag**, mxArray_tag**);
};
}}}

void codeinstrum::internal::runtime::HitsRecorder::getMCDCCombinations(
    polyspace::internal::database::SqlDb&, const mxArray_tag*, const mxArray_tag*, long) {
    _stub_raise("codeinstrum::HitsRecorder::getMCDCCombinations");
}
void codeinstrum::internal::runtime::HitsRecorder::updateConfiguration(const mxArray_tag*) {
    _stub_raise("codeinstrum::HitsRecorder::updateConfiguration");
}
void codeinstrum::internal::runtime::startDBRecord(
    const std::string&, const std::string&, const std::string&, const mxArray_tag*) {
    _stub_raise("codeinstrum::startDBRecord");
}
void codeinstrum::internal::runtime::TraceabilityData::getDecisionsInfo(
    mxArray_tag**, mxArray_tag**, mxArray_tag**, mxArray_tag**,
    mxArray_tag**, bool, bool, std::string, bool) {
    _stub_raise("TraceabilityData::getDecisionsInfo");
}
void codeinstrum::internal::runtime::TraceabilityData::getInstrumentationPoints(
    std::string, mxArray_tag**, mxArray_tag**, mxArray_tag**) {
    _stub_raise("TraceabilityData::getInstrumentationPoints");
}

/* mvm */
namespace cmddistributor { enum RunOptions { RunDefault = 0 }; }
namespace mvm {
struct MVM {
    void feval(const std::string& fn,
               const std::vector<const mxArray_tag*>& args,
               std::size_t nout,
               cmddistributor::RunOptions opts,
               foundation::msg_svc::exchange::IDType id);
};
}

void mvm::MVM::feval(const std::string& /*fn*/,
                      const std::vector<const mxArray_tag*>& /*args*/,
                      std::size_t /*nout*/,
                      cmddistributor::RunOptions /*opts*/,
                      foundation::msg_svc::exchange::IDType /*id*/) {
    _stub_raise("mvm::MVM::feval");
}

/* cmddistributor */
namespace cmddistributor { namespace detail {
template<typename T>
struct FEvalOpaqueDataResult {
    void createResult(const foundation::msg_svc::exchange::IDType& id,
                      std::vector<mxArray_tag*>& out) const;
};
void nullSafeMxConstVecDestroy(std::vector<const mxArray_tag*>& /*v*/) {}
void serializeMxArrays(const std::vector<const mxArray_tag*>& /*v*/) {
    _stub_raise("cmddistributor::detail::serializeMxArrays");
}
}}

template<>
void cmddistributor::detail::FEvalOpaqueDataResult<void>::createResult(
    const foundation::msg_svc::exchange::IDType& /*id*/,
    std::vector<mxArray_tag*>& /*out*/) const {
    _stub_raise("cmddistributor::detail::FEvalOpaqueDataResult<void>::createResult");
}

/* ── Extra symbols required by real MEX files but not in the 230-symbol spec ─ */
/* mxWarningMsgId — required by c_beautifier.mexa64 */
void mxWarningMsgId(const resource_core::BaseMsgID& /*id*/) { /* no-op warning */ }
