/* Portable WIC subset: an imaging factory and memory bitmaps in the 32bpp
 * premultiplied BGRA format that Direct2D bitmap render targets draw into.
 * Declarations follow the Microsoft documentation. */
#ifndef ZIRAN_DIRECT2D_WIC_H
#define ZIRAN_DIRECT2D_WIC_H

#include "com.h"

typedef GUID WICPixelFormatGUID;
typedef const GUID *REFWICPixelFormatGUID;

typedef struct {
  INT X, Y, Width, Height;
} WICRect;

typedef enum {
  WICBitmapNoCache = 0,
  WICBitmapCacheOnDemand = 1,
  WICBitmapCacheOnLoad = 2
} WICBitmapCreateCacheOption;

enum { CLSCTX_INPROC_SERVER = 1 };

enum { COINIT_MULTITHREADED = 0, COINIT_APARTMENTTHREADED = 2 };

#define WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT ((HRESULT)0x88982F80)

static const CLSID CLSID_WICImagingFactory = {
    0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
static const IID IID_IWICImagingFactory = {
    0xec5ec8a9, 0xc395, 0x4314, {0x9c, 0x77, 0x54, 0xd7, 0xa9, 0x35, 0xff, 0x70}};
static const IID IID_IWICBitmapSource = {
    0x00000120, 0xa8f2, 0x4877, {0xba, 0x0a, 0xfd, 0x2b, 0x66, 0x45, 0xfb, 0x94}};
static const IID IID_IWICBitmap = {
    0x00000121, 0xa8f2, 0x4877, {0xba, 0x0a, 0xfd, 0x2b, 0x66, 0x45, 0xfb, 0x94}};
static const GUID GUID_WICPixelFormat32bppPBGRA = {
    0x6fddc324, 0x4e03, 0x4bfe, {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x10}};

typedef struct IWICBitmapSource IWICBitmapSource;
typedef struct IWICBitmap IWICBitmap;
typedef struct IWICImagingFactory IWICImagingFactory;

#define D2D_WIC_SOURCE_METHODS(T)                                                      \
  HRESULT (*QueryInterface)(T * This, REFIID riid, void **object);                     \
  ULONG (*AddRef)(T * This);                                                           \
  ULONG (*Release)(T * This);                                                          \
  HRESULT (*GetSize)(T * This, UINT * width, UINT * height);                           \
  HRESULT (*GetPixelFormat)(T * This, WICPixelFormatGUID * format);                    \
  HRESULT (*CopyPixels)(T * This, const WICRect *rect, UINT stride, UINT size,         \
                        BYTE *buffer);

typedef struct IWICBitmapSourceVtbl {
  D2D_WIC_SOURCE_METHODS(IWICBitmapSource)
} IWICBitmapSourceVtbl;

struct IWICBitmapSource {
  const IWICBitmapSourceVtbl *lpVtbl;
};

typedef struct IWICBitmapVtbl {
  D2D_WIC_SOURCE_METHODS(IWICBitmap)
} IWICBitmapVtbl;

struct IWICBitmap {
  const IWICBitmapVtbl *lpVtbl;
};

typedef struct IWICImagingFactoryVtbl {
  HRESULT (*QueryInterface)(IWICImagingFactory *This, REFIID riid, void **object);
  ULONG (*AddRef)(IWICImagingFactory *This);
  ULONG (*Release)(IWICImagingFactory *This);
  HRESULT (*CreateBitmap)(IWICImagingFactory *This, UINT width, UINT height,
                          REFWICPixelFormatGUID format,
                          WICBitmapCreateCacheOption option, IWICBitmap **bitmap);
} IWICImagingFactoryVtbl;

struct IWICImagingFactory {
  const IWICImagingFactoryVtbl *lpVtbl;
};

#define IWICBitmapSource_Release(this) (this)->lpVtbl->Release(this)
#define IWICBitmapSource_GetSize(this, A, B) (this)->lpVtbl->GetSize(this, A, B)
#define IWICBitmapSource_GetPixelFormat(this, A) (this)->lpVtbl->GetPixelFormat(this, A)
#define IWICBitmapSource_CopyPixels(this, A, B, C, D)                                  \
  (this)->lpVtbl->CopyPixels(this, A, B, C, D)
#define IWICBitmap_Release(this) (this)->lpVtbl->Release(this)
#define IWICBitmap_GetSize(this, A, B) (this)->lpVtbl->GetSize(this, A, B)
#define IWICBitmap_GetPixelFormat(this, A) (this)->lpVtbl->GetPixelFormat(this, A)
#define IWICBitmap_CopyPixels(this, A, B, C, D)                                        \
  (this)->lpVtbl->CopyPixels(this, A, B, C, D)
#define IWICImagingFactory_Release(this) (this)->lpVtbl->Release(this)
#define IWICImagingFactory_CreateBitmap(this, A, B, C, D, E)                           \
  (this)->lpVtbl->CreateBitmap(this, A, B, C, D, E)

typedef struct {
  D2dObject base;
  UINT width, height, stride;
  BYTE *pixels;
} D2dWicBitmap;

D2D_API void d2d_wic_bitmap_destroy(void *self) {
  free(((D2dWicBitmap *)self)->pixels);
}

D2D_API HRESULT d2d_wic_query(IWICBitmap *b, REFIID riid, void **object) {
  return d2d_query(b, riid, object);
}

D2D_API ULONG d2d_wic_add_ref(IWICBitmap *b) {
  return d2d_add_ref(b);
}

D2D_API ULONG d2d_wic_release(IWICBitmap *b) {
  return d2d_release(b);
}

D2D_API HRESULT d2d_wic_size(IWICBitmap *self, UINT *width, UINT *height) {
  D2dWicBitmap *b = (D2dWicBitmap *)self;
  if (!width || !height) {
    return E_INVALIDARG;
  }
  *width = b->width;
  *height = b->height;
  return S_OK;
}

D2D_API HRESULT d2d_wic_format(IWICBitmap *self, WICPixelFormatGUID *format) {
  (void)self;
  if (!format) {
    return E_INVALIDARG;
  }
  *format = GUID_WICPixelFormat32bppPBGRA;
  return S_OK;
}

D2D_API HRESULT d2d_wic_copy(IWICBitmap *self, const WICRect *rect, UINT stride,
                             UINT size, BYTE *buffer) {
  D2dWicBitmap *b = (D2dWicBitmap *)self;
  WICRect all = {0, 0, (INT)b->width, (INT)b->height};
  WICRect r = rect ? *rect : all;
  if (!buffer || r.X < 0 || r.Y < 0 || r.Width < 0 || r.Height < 0 ||
      (UINT)(r.X + r.Width) > b->width || (UINT)(r.Y + r.Height) > b->height ||
      stride < (UINT)r.Width * 4 ||
      (r.Height && size < stride * (UINT)(r.Height - 1) + (UINT)r.Width * 4)) {
    return E_INVALIDARG;
  }
  for (INT y = 0; y < r.Height; y++) {
    memcpy(buffer + (size_t)y * stride,
           b->pixels + (size_t)(r.Y + y) * b->stride + (size_t)r.X * 4,
           (size_t)r.Width * 4);
  }
  return S_OK;
}

static const IWICBitmapVtbl d2d_wic_bitmap_methods = {d2d_wic_query,   d2d_wic_add_ref,
                                                      d2d_wic_release, d2d_wic_size,
                                                      d2d_wic_format,  d2d_wic_copy};
static const IID *const d2d_wic_bitmap_iids[] = {&IID_IWICBitmapSource, &IID_IWICBitmap,
                                                 NULL};

D2D_API HRESULT d2d_wic_factory_query(IWICImagingFactory *f, REFIID riid,
                                      void **object) {
  return d2d_query(f, riid, object);
}

D2D_API ULONG d2d_wic_factory_add_ref(IWICImagingFactory *f) {
  return d2d_add_ref(f);
}

D2D_API ULONG d2d_wic_factory_release(IWICImagingFactory *f) {
  return d2d_release(f);
}

D2D_API HRESULT d2d_wic_create_bitmap(IWICImagingFactory *self, UINT width, UINT height,
                                      REFWICPixelFormatGUID format,
                                      WICBitmapCreateCacheOption option,
                                      IWICBitmap **bitmap) {
  (void)self;
  (void)option;
  if (!bitmap) {
    return E_INVALIDARG;
  }
  *bitmap = NULL;
  if (!d2d_guid_equal(format, &GUID_WICPixelFormat32bppPBGRA)) {
    return WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT;
  }
  if (!width || !height || width > 32768 || height > 32768) {
    return E_INVALIDARG;
  }
  D2dWicBitmap *b = (D2dWicBitmap *)d2d_object(sizeof *b, &d2d_wic_bitmap_methods,
                                               d2d_wic_bitmap_iids);
  if (!b) {
    return E_OUTOFMEMORY;
  }
  b->base.destroy = d2d_wic_bitmap_destroy;
  b->width = width;
  b->height = height;
  b->stride = width * 4;
  b->pixels = (BYTE *)calloc((size_t)b->stride * height, 1);
  if (!b->pixels) {
    free(b);
    return E_OUTOFMEMORY;
  }
  *bitmap = (IWICBitmap *)b;
  return S_OK;
}

static const IWICImagingFactoryVtbl d2d_wic_factory_methods = {
    d2d_wic_factory_query, d2d_wic_factory_add_ref, d2d_wic_factory_release,
    d2d_wic_create_bitmap};
static const IID *const d2d_wic_factory_iids[] = {&IID_IWICImagingFactory, NULL};

/* COM activation for the classes this module implements. */
D2D_API HRESULT CoInitializeEx(void *reserved, DWORD model) {
  (void)reserved;
  (void)model;
  return S_OK;
}

D2D_API void CoUninitialize(void) {
}

D2D_API HRESULT CoCreateInstance(REFCLSID clsid, IUnknown *outer, DWORD context,
                                 REFIID riid, void **object) {
  (void)context;
  if (!object) {
    return E_POINTER;
  }
  *object = NULL;
  if (outer || !d2d_guid_equal(clsid, &CLSID_WICImagingFactory)) {
    return (HRESULT)0x80040154; /* REGDB_E_CLASSNOTREG */
  }
  void *f =
      d2d_object(sizeof(D2dObject), &d2d_wic_factory_methods, d2d_wic_factory_iids);
  if (!f) {
    return E_OUTOFMEMORY;
  }
  HRESULT hr = d2d_query(f, riid, object);
  d2d_release(f);
  return hr;
}

#endif
