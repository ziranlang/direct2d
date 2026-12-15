/* Portable COM base types shared by the Direct2D, DirectWrite and WIC
 * headers. Objects are C structs whose first member points at a constant
 * table of methods, as in the Windows C bindings. Declarations follow the
 * Microsoft documentation; this file contains no Windows SDK source. */
#ifndef ZIRAN_DIRECT2D_COM_H
#define ZIRAN_DIRECT2D_COM_H

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define D2D_API static inline

typedef int32_t HRESULT;
typedef int BOOL;
typedef int INT;
typedef int32_t INT32;
typedef uint32_t UINT;
typedef uint32_t UINT32;
typedef uint64_t UINT64;
typedef uint32_t ULONG;
typedef uint32_t DWORD;
typedef uint16_t WCHAR;
typedef uint8_t BYTE;
typedef float FLOAT;

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#define S_OK ((HRESULT)0)
#define S_FALSE ((HRESULT)1)
#define E_NOTIMPL ((HRESULT)0x80004001)
#define E_NOINTERFACE ((HRESULT)0x80004002)
#define E_POINTER ((HRESULT)0x80004003)
#define E_FAIL ((HRESULT)0x80004005)
#define E_OUTOFMEMORY ((HRESULT)0x8007000E)
#define E_INVALIDARG ((HRESULT)0x80070057)
#define SUCCEEDED(hr) ((HRESULT)(hr) >= 0)
#define FAILED(hr) ((HRESULT)(hr) < 0)

typedef struct {
  uint32_t Data1;
  uint16_t Data2, Data3;
  uint8_t Data4[8];
} GUID;

typedef GUID IID;
typedef GUID CLSID;
#define REFIID const IID *
#define REFCLSID const CLSID *
#define REFGUID const GUID *

D2D_API int d2d_guid_equal(const GUID *a, const GUID *b) {
  return a && b && !memcmp(a, b, sizeof *a);
}

static const IID IID_IUnknown = {
    0x00000000, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

typedef struct IUnknown IUnknown;

typedef struct IUnknownVtbl {
  HRESULT (*QueryInterface)(IUnknown *This, REFIID riid, void **object);
  ULONG (*AddRef)(IUnknown *This);
  ULONG (*Release)(IUnknown *This);
} IUnknownVtbl;

struct IUnknown {
  const IUnknownVtbl *lpVtbl;
};

#define IUnknown_QueryInterface(this, A, B) (this)->lpVtbl->QueryInterface(this, A, B)
#define IUnknown_AddRef(this) (this)->lpVtbl->AddRef(this)
#define IUnknown_Release(this) (this)->lpVtbl->Release(this)

/* Every portable object starts with its method table and a reference count.
 * IIDS lists the interfaces the object answers, ending with a null entry. */
typedef struct {
  const void *lpVtbl;
  ULONG references;
  const IID *const *iids;
  void (*destroy)(void *self);
} D2dObject;

D2D_API HRESULT d2d_query(void *self, REFIID riid, void **object) {
  D2dObject *o = (D2dObject *)self;
  if (!object) {
    return E_POINTER;
  }
  *object = NULL;
  int known = d2d_guid_equal(riid, &IID_IUnknown);
  for (int i = 0; !known && o->iids && o->iids[i]; i++) {
    known = d2d_guid_equal(riid, o->iids[i]);
  }
  if (!known) {
    return E_NOINTERFACE;
  }
  o->references++;
  *object = self;
  return S_OK;
}

D2D_API ULONG d2d_add_ref(void *self) {
  return ++((D2dObject *)self)->references;
}

D2D_API ULONG d2d_release(void *self) {
  D2dObject *o = (D2dObject *)self;
  ULONG left = --o->references;
  if (!left) {
    if (o->destroy) {
      o->destroy(self);
    }
    free(self);
  }
  return left;
}

D2D_API void *d2d_object(size_t size, const void *methods, const IID *const *iids) {
  D2dObject *o = (D2dObject *)calloc(1, size);
  if (o) {
    o->lpVtbl = methods;
    o->references = 1;
    o->iids = iids;
  }
  return o;
}

D2D_API size_t d2d_wide_length(const WCHAR *s) {
  size_t n = 0;
  while (s && s[n]) {
    n++;
  }
  return n;
}

#endif
