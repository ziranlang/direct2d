/* DirectWrite file resources. The stream owns immutable bytes. Table views
 * retain their stream, so closing a file never invalidates a live face. */
#ifndef ZIRAN_DWRITE_FONTS_H
#define ZIRAN_DWRITE_FONTS_H
#include <stdio.h>
#include <sys/stat.h>
#include "../raster/truetype.h"
#define DWRITE_E_FILEFORMAT ((HRESULT)0x88985000)
#define DWRITE_E_FILENOTFOUND ((HRESULT)0x88985003)
#define DWRITE_E_ALREADYREGISTERED ((HRESULT)0x88985006)

typedef struct IDWriteFontFileStreamVtbl {
  DW_UNKNOWN(IDWriteFontFileStream)
  HRESULT (*ReadFileFragment)(IDWriteFontFileStream *, const void **, UINT64, UINT64,
                              void **);
  void (*ReleaseFileFragment)(IDWriteFontFileStream *, void *);
  HRESULT (*GetFileSize)(IDWriteFontFileStream *, UINT64 *);
  HRESULT (*GetLastWriteTime)(IDWriteFontFileStream *, UINT64 *);
} IDWriteFontFileStreamVtbl;

#define IDWriteFontFileStream_QueryInterface(self, a, b)                               \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteFontFileStream_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteFontFileStream_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteFontFileStream_ReadFileFragment(self, a, b, c, d)                       \
  (self)->lpVtbl->ReadFileFragment(self, a, b, c, d)
#define IDWriteFontFileStream_ReleaseFileFragment(self, a)                             \
  (self)->lpVtbl->ReleaseFileFragment(self, a)
#define IDWriteFontFileStream_GetFileSize(self, a) (self)->lpVtbl->GetFileSize(self, a)
#define IDWriteFontFileStream_GetLastWriteTime(self, a)                                \
  (self)->lpVtbl->GetLastWriteTime(self, a)

typedef struct IDWriteFontFileLoaderVtbl {
  DW_UNKNOWN(IDWriteFontFileLoader)
  HRESULT (*CreateStreamFromKey)(IDWriteFontFileLoader *, const void *, UINT32,
                                 IDWriteFontFileStream **);
} IDWriteFontFileLoaderVtbl;

#define IDWriteFontFileLoader_QueryInterface(self, a, b)                               \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteFontFileLoader_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteFontFileLoader_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteFontFileLoader_CreateStreamFromKey(self, a, b, c)                       \
  (self)->lpVtbl->CreateStreamFromKey(self, a, b, c)

typedef struct IDWriteLocalFontFileLoaderVtbl {
  DW_UNKNOWN(IDWriteLocalFontFileLoader)
  HRESULT (*CreateStreamFromKey)(IDWriteLocalFontFileLoader *, const void *, UINT32,
                                 IDWriteFontFileStream **);
  HRESULT (*GetFilePathLengthFromKey)(IDWriteLocalFontFileLoader *, const void *,
                                      UINT32, UINT32 *);
  HRESULT (*GetFilePathFromKey)(IDWriteLocalFontFileLoader *, const void *, UINT32,
                                WCHAR *, UINT32);
  HRESULT (*GetLastWriteTimeFromKey)(IDWriteLocalFontFileLoader *, const void *, UINT32,
                                     FILETIME *);
} IDWriteLocalFontFileLoaderVtbl;

#define IDWriteLocalFontFileLoader_QueryInterface(self, a, b)                          \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteLocalFontFileLoader_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteLocalFontFileLoader_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteLocalFontFileLoader_CreateStreamFromKey(self, a, b, c)                  \
  (self)->lpVtbl->CreateStreamFromKey(self, a, b, c)
#define IDWriteLocalFontFileLoader_GetFilePathLengthFromKey(self, a, b, c)             \
  (self)->lpVtbl->GetFilePathLengthFromKey(self, a, b, c)
#define IDWriteLocalFontFileLoader_GetFilePathFromKey(self, a, b, c, d)                \
  (self)->lpVtbl->GetFilePathFromKey(self, a, b, c, d)
#define IDWriteLocalFontFileLoader_GetLastWriteTimeFromKey(self, a, b, c)              \
  (self)->lpVtbl->GetLastWriteTimeFromKey(self, a, b, c)

typedef struct IDWriteFontFileVtbl {
  DW_UNKNOWN(IDWriteFontFile)
  HRESULT (*GetReferenceKey)(IDWriteFontFile *, const void **, UINT32 *);
  HRESULT (*GetLoader)(IDWriteFontFile *, IDWriteFontFileLoader **);
  HRESULT (*Analyze)(IDWriteFontFile *, BOOL *, DWRITE_FONT_FILE_TYPE *,
                     DWRITE_FONT_FACE_TYPE *, UINT32 *);
} IDWriteFontFileVtbl;

#define IDWriteFontFile_QueryInterface(self, a, b)                                     \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteFontFile_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteFontFile_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteFontFile_GetReferenceKey(self, a, b)                                    \
  (self)->lpVtbl->GetReferenceKey(self, a, b)
#define IDWriteFontFile_GetLoader(self, a) (self)->lpVtbl->GetLoader(self, a)
#define IDWriteFontFile_Analyze(self, a, b, c, d)                                      \
  (self)->lpVtbl->Analyze(self, a, b, c, d)

#include "geometry_sink.h"

typedef struct IDWriteFontFaceVtbl {
  DW_UNKNOWN(IDWriteFontFace)
  DWRITE_FONT_FACE_TYPE (*GetType)(IDWriteFontFace *);
  HRESULT (*GetFiles)(IDWriteFontFace *, UINT32 *, IDWriteFontFile **);
  UINT32 (*GetIndex)(IDWriteFontFace *);
  DWRITE_FONT_SIMULATIONS (*GetSimulations)(IDWriteFontFace *);
  BOOL (*IsSymbolFont)(IDWriteFontFace *);
  void (*GetMetrics)(IDWriteFontFace *, DWRITE_FONT_METRICS *);
  UINT16 (*GetGlyphCount)(IDWriteFontFace *);
  HRESULT (*GetDesignGlyphMetrics)(IDWriteFontFace *, const UINT16 *, UINT32,
                                   DWRITE_GLYPH_METRICS *, BOOL);
  HRESULT (*GetGlyphIndices)(IDWriteFontFace *, const UINT32 *, UINT32, UINT16 *);
  HRESULT (*TryGetFontTable)(IDWriteFontFace *, UINT32, const void **, UINT32 *,
                             void **, BOOL *);
  void (*ReleaseFontTable)(IDWriteFontFace *, void *);
  HRESULT (*GetRecommendedRenderingMode)(IDWriteFontFace *, FLOAT, FLOAT,
                                         DWRITE_MEASURING_MODE,
                                         IDWriteRenderingParams *,
                                         DWRITE_RENDERING_MODE *);
  HRESULT (*GetGdiCompatibleMetrics)(IDWriteFontFace *, FLOAT, FLOAT,
                                     const DWRITE_MATRIX *, DWRITE_FONT_METRICS *);
  HRESULT (*GetGdiCompatibleGlyphMetrics)(IDWriteFontFace *, FLOAT, FLOAT,
                                          const DWRITE_MATRIX *, BOOL, const UINT16 *,
                                          UINT32, DWRITE_GLYPH_METRICS *, BOOL);
  HRESULT (*GetGlyphRunOutline)(IDWriteFontFace *, FLOAT, const UINT16 *, const FLOAT *,
                                const DWRITE_GLYPH_OFFSET *, UINT32, BOOL, BOOL,
                                IDWriteGeometrySink *);
} IDWriteFontFaceVtbl;

#define IDWriteFontFace_GetGlyphRunOutline(self, a, b, c, d, e, f, g, h)               \
  (self)->lpVtbl->GetGlyphRunOutline(self, a, b, c, d, e, f, g, h)

#define IDWriteFontFace_QueryInterface(self, a, b)                                     \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteFontFace_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteFontFace_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteFontFace_GetType(self) (self)->lpVtbl->GetType(self)
#define IDWriteFontFace_GetFiles(self, a, b) (self)->lpVtbl->GetFiles(self, a, b)
#define IDWriteFontFace_GetIndex(self) (self)->lpVtbl->GetIndex(self)
#define IDWriteFontFace_GetSimulations(self) (self)->lpVtbl->GetSimulations(self)
#define IDWriteFontFace_IsSymbolFont(self) (self)->lpVtbl->IsSymbolFont(self)
#define IDWriteFontFace_GetMetrics(self, a) (self)->lpVtbl->GetMetrics(self, a)
#define IDWriteFontFace_GetGlyphCount(self) (self)->lpVtbl->GetGlyphCount(self)
#define IDWriteFontFace_GetDesignGlyphMetrics(self, a, b, c, d)                        \
  (self)->lpVtbl->GetDesignGlyphMetrics(self, a, b, c, d)
#define IDWriteFontFace_GetGlyphIndices(self, a, b, c)                                 \
  (self)->lpVtbl->GetGlyphIndices(self, a, b, c)
#define IDWriteFontFace_TryGetFontTable(self, a, b, c, d, e)                           \
  (self)->lpVtbl->TryGetFontTable(self, a, b, c, d, e)
#define IDWriteFontFace_ReleaseFontTable(self, a)                                      \
  (self)->lpVtbl->ReleaseFontTable(self, a)
#define IDWriteFontFace_GetRecommendedRenderingMode(self, a, b, c, d, e)               \
  (self)->lpVtbl->GetRecommendedRenderingMode(self, a, b, c, d, e)
#define IDWriteFontFace_GetGdiCompatibleMetrics(self, a, b, c, d)                      \
  (self)->lpVtbl->GetGdiCompatibleMetrics(self, a, b, c, d)
#define IDWriteFontFace_GetGdiCompatibleGlyphMetrics(self, a, b, c, d, e, f, g, h)     \
  (self)->lpVtbl->GetGdiCompatibleGlyphMetrics(self, a, b, c, d, e, f, g, h)

typedef struct {
  D2dObject base;
  BYTE *data;
  UINT32 size;
  UINT64 time;
} DwStream;

D2D_API void dw_stream_destroy(void *self) {
  free(((DwStream *)self)->data);
}

D2D_API HRESULT dw_fragment(IDWriteFontFileStream *self, const void **out, UINT64 start,
                            UINT64 len, void **context) {
  DwStream *s = (DwStream *)self;
  if (!out || !context) {
    return E_INVALIDARG;
  }
  *out = NULL;
  *context = NULL;
  if (start > s->size || len > s->size - start) {
    return E_FAIL;
  }
  *out = s->data + start;
  return S_OK;
}

D2D_API void dw_unfragment(IDWriteFontFileStream *self, void *context) {
  (void)self;
  (void)context; /* No per-fragment allocation for an in-memory stream. */
}

D2D_API HRESULT dw_stream_size(IDWriteFontFileStream *self, UINT64 *out) {
  if (!out) {
    return E_POINTER;
  }
  *out = ((DwStream *)self)->size;
  return S_OK;
}

D2D_API HRESULT dw_stream_time(IDWriteFontFileStream *self, UINT64 *out) {
  if (!out) {
    return E_POINTER;
  }
  *out = ((DwStream *)self)->time;
  return *out ? S_OK : E_NOTIMPL;
}
DW_OBJECT(IDWriteFontFileStream, dw_stream)
static const IDWriteFontFileStreamVtbl dw_stream_methods = {
    dw_stream_query, dw_stream_add_ref, dw_stream_release, dw_fragment,
    dw_unfragment,   dw_stream_size,    dw_stream_time};

/* A local key contains the FILETIME followed by a terminated UTF-16 path. */
D2D_API HRESULT dw_key_length(IDWriteLocalFontFileLoader *self, const void *key,
                              UINT32 size, UINT32 *out) {
  (void)self;
  if (!key || !out || size < 10 || size % 2) {
    return E_INVALIDARG;
  }
  const BYTE *p = (const BYTE *)key;
  if (p[size - 1] || p[size - 2]) {
    return E_INVALIDARG;
  }
  *out = (size - 10) / 2;
  return S_OK;
}

D2D_API HRESULT dw_key_path(IDWriteLocalFontFileLoader *self, const void *key, UINT32 n,
                            WCHAR *path, UINT32 cap) {
  UINT32 len;
  if (!path || FAILED(dw_key_length(self, key, n, &len))) {
    return E_INVALIDARG;
  }
  if (cap <= len) {
    return (HRESULT)0x8007007a;
  }
  memcpy(path, (const BYTE *)key + 8, n - 8);
  return S_OK;
}

D2D_API HRESULT dw_key_time(IDWriteLocalFontFileLoader *self, const void *key, UINT32 n,
                            FILETIME *out) {
  UINT32 len;
  if (!out || FAILED(dw_key_length(self, key, n, &len))) {
    return E_INVALIDARG;
  }
  memcpy(out, key, sizeof *out);
  return S_OK;
}

D2D_API char *dw_path_utf8(const WCHAR *path, UINT32 len) {
  char *name = (char *)malloc((size_t)len * 3 + 1);
  if (!name) {
    return NULL;
  }
  char *p = name;
  for (UINT32 i = 0; i < len; i++) {
    UINT32 c = path[i];
    if (c >= 0xd800 && c < 0xdc00 && i + 1 < len && path[i + 1] >= 0xdc00 &&
        path[i + 1] < 0xe000) {
      c = 0x10000 + ((c - 0xd800) << 10) + path[++i] - 0xdc00;
    }
    if (!c || (c >= 0xd800 && c < 0xe000)) {
      free(name);
      return NULL;
    }
    if (c < 128) {
      *p++ = (char)c;
      continue;
    }
    if (c < 2048) {
      *p++ = (char)(192 | (c >> 6));
    } else {
      if (c < 65536) {
        *p++ = (char)(224 | (c >> 12));
      } else {
        *p++ = (char)(240 | (c >> 18));
        *p++ = (char)(128 | ((c >> 12) & 63));
      }
      *p++ = (char)(128 | ((c >> 6) & 63));
    }
    *p++ = (char)(128 | (c & 63));
  }
  *p = 0;
  return name;
}

/* FILETIME counts 100 ns units from 1601. A file key can carry a caller's
 * version stamp, while the stream reports the filesystem's modification time. */
D2D_API UINT64 dw_file_time(const char *path) {
  struct stat st;
  if (stat(path, &st)) {
    return 0;
  }
  return ((UINT64)st.st_mtime + 11644473600ULL) * 10000000ULL;
}

D2D_API HRESULT dw_local_open(IDWriteLocalFontFileLoader *self, const void *key,
                              UINT32 n, IDWriteFontFileStream **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  UINT32 len;
  if (FAILED(dw_key_length(self, key, n, &len))) {
    return E_INVALIDARG;
  }
  WCHAR *path = (WCHAR *)malloc(n - 8);
  if (!path) {
    return E_OUTOFMEMORY;
  }
  memcpy(path, (const BYTE *)key + 8, n - 8);
  char *name = dw_path_utf8(path, len);
  free(path);
  if (!name) {
    return E_INVALIDARG;
  }
  UINT64 modified = dw_file_time(name);
  FILE *fp = fopen(name, "rb");
  free(name);
  if (!fp) {
    return DWRITE_E_FILENOTFOUND;
  }
  long size = fseek(fp, 0, SEEK_END) ? -1 : ftell(fp);
  if (size < 0 || size > 0x7fffffff || fseek(fp, 0, SEEK_SET)) {
    fclose(fp);
    return E_FAIL;
  }
  DwStream *s = (DwStream *)d2d_object(sizeof *s, &dw_stream_methods, dw_stream_iids);
  if (!s) {
    fclose(fp);
    return E_OUTOFMEMORY;
  }
  s->base.destroy = dw_stream_destroy;
  s->data = (BYTE *)malloc(size ? size : 1);
  s->size = (UINT32)size;
  s->time = modified;
  if (!s->data) {
    fclose(fp);
    d2d_release(s);
    return E_OUTOFMEMORY;
  }
  size_t read = fread(s->data, 1, size, fp);
  fclose(fp);
  if (read != (size_t)size) {
    d2d_release(s);
    return E_FAIL;
  }
  *out = (IDWriteFontFileStream *)s;
  return S_OK;
}

D2D_API HRESULT dw_local_query(IDWriteLocalFontFileLoader *self, REFIID id,
                               void **out) {
  return d2d_query(self, id, out);
}

D2D_API ULONG dw_local_add_ref(IDWriteLocalFontFileLoader *self) {
  return d2d_add_ref(self);
}

D2D_API ULONG dw_local_release(IDWriteLocalFontFileLoader *self) {
  return d2d_release(self);
}

static const IID *const dw_local_iids[] = {&IID_IDWriteLocalFontFileLoader,
                                           &IID_IDWriteFontFileLoader, NULL};
static const IDWriteLocalFontFileLoaderVtbl dw_local_methods = {
    dw_local_query, dw_local_add_ref, dw_local_release, dw_local_open,
    dw_key_length,  dw_key_path,      dw_key_time};

typedef struct {
  D2dObject base;
  IDWriteFontFileLoader *loader;
  BYTE *key;
  UINT32 size;
} DwFile;

D2D_API void dw_file_destroy(void *self) {
  DwFile *f = (DwFile *)self;
  IDWriteFontFileLoader_Release(f->loader);
  free(f->key);
}

D2D_API HRESULT dw_get_key(IDWriteFontFile *self, const void **key, UINT32 *n) {
  if (!key || !n) {
    return E_INVALIDARG;
  }
  DwFile *f = (DwFile *)self;
  *key = f->key;
  *n = f->size;
  return S_OK;
}

D2D_API HRESULT dw_get_loader(IDWriteFontFile *self, IDWriteFontFileLoader **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = ((DwFile *)self)->loader;
  IDWriteFontFileLoader_AddRef(*out);
  return S_OK;
}

typedef struct {
  IDWriteFontFileStream *stream;
  void *context;
  ZrTtView data;
  ZrTtFace face;
} DwFontData;

D2D_API void dw_close_data(DwFontData *d) {
  if (d->stream) {
    if (d->data.p) {
      IDWriteFontFileStream_ReleaseFileFragment(d->stream, d->context);
    }
    IDWriteFontFileStream_Release(d->stream);
    d->stream = NULL;
  }
}

D2D_API HRESULT dw_open_data(IDWriteFontFile *self, DwFontData *d) {
  const void *key = NULL;
  UINT32 n = 0;
  IDWriteFontFileLoader *loader = NULL;
  HRESULT hr = IDWriteFontFile_GetReferenceKey(self, &key, &n);
  if (FAILED(hr)) {
    return hr;
  }
  hr = IDWriteFontFile_GetLoader(self, &loader);
  if (FAILED(hr)) {
    return hr;
  }
  hr = IDWriteFontFileLoader_CreateStreamFromKey(loader, key, n, &d->stream);
  IDWriteFontFileLoader_Release(loader);
  if (FAILED(hr)) {
    return hr;
  }
  UINT64 size = 0;
  hr = IDWriteFontFileStream_GetFileSize(d->stream, &size);
  if (SUCCEEDED(hr) && size > 0x7fffffff) {
    hr = DWRITE_E_FILEFORMAT;
  }
  if (SUCCEEDED(hr)) {
    const void *bytes = NULL;
    hr =
        IDWriteFontFileStream_ReadFileFragment(d->stream, &bytes, 0, size, &d->context);
    if (SUCCEEDED(hr)) {
      d->data.p = (const BYTE *)bytes;
      d->data.n = (int)size;
      if (!zr_tt_open(&d->face, d->data.p, d->data.n)) {
        hr = DWRITE_E_FILEFORMAT;
      }
    }
  }
  if (FAILED(hr)) {
    dw_close_data(d);
  }
  return hr;
}

D2D_API HRESULT dw_analyze(IDWriteFontFile *self, BOOL *ok, DWRITE_FONT_FILE_TYPE *file,
                           DWRITE_FONT_FACE_TYPE *face, UINT32 *count) {
  if (!ok || !file || !count) {
    return E_INVALIDARG;
  }
  DwFontData data = {0};
  HRESULT hr = dw_open_data(self, &data);
  *ok = SUCCEEDED(hr);
  *file = *ok ? DWRITE_FONT_FILE_TYPE_TRUETYPE : DWRITE_FONT_FILE_TYPE_UNKNOWN;
  if (face) {
    *face = *ok ? DWRITE_FONT_FACE_TYPE_TRUETYPE : DWRITE_FONT_FACE_TYPE_UNKNOWN;
  }
  *count = *ok ? 1 : 0;
  dw_close_data(&data);
  return hr == DWRITE_E_FILEFORMAT ? S_OK : hr;
}
DW_OBJECT(IDWriteFontFile, dw_file)
static const IDWriteFontFileVtbl dw_file_methods = {dw_file_query,   dw_file_add_ref,
                                                    dw_file_release, dw_get_key,
                                                    dw_get_loader,   dw_analyze};

D2D_API HRESULT dw_file_reference(IDWriteFontFileLoader *loader, const void *key,
                                  UINT32 n, IDWriteFontFile **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!loader || !key || !n) {
    return E_INVALIDARG;
  }
  DwFile *f = (DwFile *)d2d_object(sizeof *f, &dw_file_methods, dw_file_iids);
  if (!f) {
    return E_OUTOFMEMORY;
  }
  f->key = (BYTE *)malloc(n);
  if (!f->key) {
    d2d_release(f);
    return E_OUTOFMEMORY;
  }
  memcpy(f->key, key, n);
  f->size = n;
  f->loader = loader;
  IDWriteFontFileLoader_AddRef(loader);
  f->base.destroy = dw_file_destroy;
  *out = (IDWriteFontFile *)f;
  return S_OK;
}

D2D_API HRESULT dw_local_file(IDWriteFactory *self, const WCHAR *path,
                              const FILETIME *stamp, IDWriteFontFile **out) {
  (void)self;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!path || !*path) {
    return E_INVALIDARG;
  }
  size_t len = d2d_wide_length(path);
  if (len > 0x7ffffff0) {
    return E_INVALIDARG;
  }
  UINT32 size = 10 + 2 * (UINT32)len;
  BYTE *key = (BYTE *)calloc(1, size);
  if (!key) {
    return E_OUTOFMEMORY;
  }
  if (stamp) {
    memcpy(key, stamp, 8);
  } else {
    char *name = dw_path_utf8(path, (UINT32)len);
    if (!name) {
      free(key);
      return E_INVALIDARG;
    }
    UINT64 modified = dw_file_time(name);
    free(name);
    if (!modified) {
      free(key);
      return DWRITE_E_FILENOTFOUND;
    }
    FILETIME actual = {(DWORD)modified, (DWORD)(modified >> 32)};
    memcpy(key, &actual, 8);
  }
  memcpy(key + 8, path, size - 8);
  IDWriteFontFileLoader *loader = (IDWriteFontFileLoader *)d2d_object(
      sizeof(D2dObject), &dw_local_methods, dw_local_iids);
  HRESULT hr = loader ? dw_file_reference(loader, key, size, out) : E_OUTOFMEMORY;
  if (loader) {
    d2d_release(loader);
  }
  free(key);
  return hr;
}

typedef struct {
  D2dObject base;
  DwFontData font;
  IDWriteFontFile *file;
  DWRITE_FONT_SIMULATIONS simulations;
  DWRITE_FONT_METRICS metrics;
  BOOL symbol;
} DwFace;

D2D_API void dw_face_destroy(void *self) {
  DwFace *f = (DwFace *)self;
  dw_close_data(&f->font);
  if (f->file) {
    IDWriteFontFile_Release(f->file);
  }
}

D2D_API DWRITE_FONT_FACE_TYPE dw_face_type(IDWriteFontFace *self) {
  (void)self;
  return DWRITE_FONT_FACE_TYPE_TRUETYPE;
}

D2D_API HRESULT dw_face_files(IDWriteFontFace *self, UINT32 *n,
                              IDWriteFontFile **files) {
  if (!n) {
    return E_POINTER;
  }
  if (files && !*n) {
    return E_INVALIDARG;
  }
  *n = 1;
  if (files) {
    *files = ((DwFace *)self)->file;
    IDWriteFontFile_AddRef(*files);
  }
  return S_OK;
}

D2D_API UINT32 dw_face_index(IDWriteFontFace *self) {
  (void)self;
  return 0;
}

D2D_API DWRITE_FONT_SIMULATIONS dw_face_simulations(IDWriteFontFace *self) {
  return ((DwFace *)self)->simulations;
}

D2D_API BOOL dw_face_symbol(IDWriteFontFace *self) {
  return ((DwFace *)self)->symbol;
}

D2D_API void dw_face_metrics(IDWriteFontFace *self, DWRITE_FONT_METRICS *out) {
  *out = ((DwFace *)self)->metrics;
}

D2D_API UINT16 dw_glyph_count(IDWriteFontFace *self) {
  return (UINT16)((DwFace *)self)->font.face.count;
}

D2D_API HRESULT dw_glyph_ids(IDWriteFontFace *self, const UINT32 *cps, UINT32 n,
                             UINT16 *out) {
  if (n && (!cps || !out)) {
    return E_INVALIDARG;
  }
  ZrTtFace *f = &((DwFace *)self)->font.face;
  for (UINT32 i = 0; i < n; i++) {
    out[i] = cps[i] > 0x10ffff ? 0 : (UINT16)zr_tt_index(f, (int)cps[i]);
  }
  return S_OK;
}

D2D_API HRESULT dw_glyph_metrics(IDWriteFontFace *self, const UINT16 *ids, UINT32 n,
                                 DWRITE_GLYPH_METRICS *out, BOOL sideways) {
  if (n && (!ids || !out)) {
    return E_INVALIDARG;
  }
  if (sideways) {
    return E_NOTIMPL;
  }
  DwFace *face = (DwFace *)self;
  const ZrTtFace *f = &face->font.face;
  for (UINT32 i = 0; i < n; i++) {
    int id = ids[i];
    if (id >= f->count) {
      return E_INVALIDARG;
    }
    ZrTtView g = zr_tt_outline(f, id);
    int top = zr_tt_s16(g, 8), bottom = zr_tt_s16(g, 4),
        width = zr_tt_s16(g, 6) - zr_tt_s16(g, 2);
    int index = id < f->metrics ? id : f->metrics - 1;
    int advance = zr_tt_u16(f->hmtx, 4 * index),
        left = zr_tt_s16(f->hmtx, 4 * index + 2 + 2 * (id - index));
    out[i] = (DWRITE_GLYPH_METRICS){left,
                                    (UINT32)advance,
                                    advance - left - width,
                                    face->metrics.ascent - top,
                                    face->metrics.ascent + face->metrics.descent,
                                    face->metrics.descent + bottom,
                                    face->metrics.ascent};
  }
  return S_OK;
}

D2D_API HRESULT dw_face_table(IDWriteFontFace *self, UINT32 tag, const void **bytes,
                              UINT32 *n, void **context, BOOL *exists) {
  if (!bytes || !n || !context || !exists) {
    return E_POINTER;
  }
  char key[4];
  for (int i = 0; i < 4; i++) {
    key[i] = (char)(tag >> (8 * i));
  }
  ZrTtView v = zr_tt_table(((DwFace *)self)->font.data, key);
  *exists = v.p != NULL;
  *bytes = v.p;
  *n = v.n;
  *context = NULL;
  if (*exists) {
    d2d_add_ref(self);
    *context = self;
  }
  return S_OK;
}

D2D_API void dw_release_table(IDWriteFontFace *self, void *context) {
  if (context == self) {
    d2d_release(self);
  }
}

D2D_API HRESULT dw_recommend(IDWriteFontFace *self, FLOAT em, FLOAT dpi,
                             DWRITE_MEASURING_MODE mode, IDWriteRenderingParams *p,
                             DWRITE_RENDERING_MODE *out) {
  (void)self;
  if (!out || !p || em <= 0 || dpi <= 0 || (unsigned)mode > 2) {
    return E_INVALIDARG;
  }
  *out = IDWriteRenderingParams_GetRenderingMode(p);
  if (*out == DWRITE_RENDERING_MODE_DEFAULT) {
    if (em * dpi >= 100) {
      *out = DWRITE_RENDERING_MODE_OUTLINE;
    } else if (mode == DWRITE_MEASURING_MODE_GDI_CLASSIC) {
      *out = DWRITE_RENDERING_MODE_GDI_CLASSIC;
    } else if (mode == DWRITE_MEASURING_MODE_GDI_NATURAL) {
      *out = DWRITE_RENDERING_MODE_GDI_NATURAL;
    } else {
      *out = em * dpi >= 20 ? DWRITE_RENDERING_MODE_NATURAL_SYMMETRIC
                            : DWRITE_RENDERING_MODE_NATURAL;
    }
  }
  return S_OK;
}

D2D_API int dw_snap_metric(double scale, int value) {
  return (int)floor(0.5 + floor(0.5 + value * scale) / scale);
}

D2D_API HRESULT dw_gdi_metrics(IDWriteFontFace *self, FLOAT em, FLOAT dpi,
                               const DWRITE_MATRIX *m, DWRITE_FONT_METRICS *out) {
  if (!out || !(em > 0 && dpi > 0)) {
    return E_INVALIDARG;
  }
  dw_face_metrics(self, out);
  double s = em * dpi / out->designUnitsPerEm;
  if (m && m->m22) {
    s *= fabs(m->m22);
  }
  out->ascent = dw_snap_metric(s, out->ascent);
  out->descent = dw_snap_metric(s, out->descent);
  out->lineGap = dw_snap_metric(s, out->lineGap);
  out->capHeight = dw_snap_metric(s, out->capHeight);
  out->xHeight = dw_snap_metric(s, out->xHeight);
  out->underlinePosition = dw_snap_metric(s, out->underlinePosition);
  out->underlineThickness = dw_snap_metric(s, out->underlineThickness);
  out->strikethroughPosition = dw_snap_metric(s, out->strikethroughPosition);
  out->strikethroughThickness = dw_snap_metric(s, out->strikethroughThickness);
  return S_OK;
}

D2D_API HRESULT dw_gdi_glyphs(IDWriteFontFace *self, FLOAT em, FLOAT dpi,
                              const DWRITE_MATRIX *m, BOOL natural, const UINT16 *ids,
                              UINT32 n, DWRITE_GLYPH_METRICS *out, BOOL sideways) {
  if (!(em > 0 && dpi > 0)) {
    return E_INVALIDARG;
  }
  HRESULT hr = dw_glyph_metrics(self, ids, n, out, sideways);
  if (FAILED(hr)) {
    return hr;
  }
  double s = em * dpi / ((DwFace *)self)->metrics.designUnitsPerEm;
  if (m && m->m22) {
    s *= fabs(m->m22);
  }
  for (UINT32 i = 0; i < n; i++) {
    DWRITE_GLYPH_METRICS *g = out + i;
    g->leftSideBearing = dw_snap_metric(s, g->leftSideBearing);
    g->rightSideBearing = dw_snap_metric(s, g->rightSideBearing);
    if (!natural) {
      g->advanceWidth = dw_snap_metric(s, g->advanceWidth);
    }
    g->verticalOriginY = dw_snap_metric(s, g->verticalOriginY);
    g->topSideBearing = dw_snap_metric(s, g->topSideBearing);
    g->bottomSideBearing = dw_snap_metric(s, g->bottomSideBearing);
    g->advanceHeight = dw_snap_metric(s, g->advanceHeight);
  }
  return S_OK;
}

D2D_API HRESULT dw_outline(IDWriteFontFace *, FLOAT, const UINT16 *, const FLOAT *,
                           const DWRITE_GLYPH_OFFSET *, UINT32, BOOL, BOOL,
                           IDWriteGeometrySink *);
DW_OBJECT(IDWriteFontFace, dw_face)
static const IDWriteFontFaceVtbl dw_face_methods = {
    dw_face_query,   dw_face_add_ref,  dw_face_release,     dw_face_type,
    dw_face_files,   dw_face_index,    dw_face_simulations, dw_face_symbol,
    dw_face_metrics, dw_glyph_count,   dw_glyph_metrics,    dw_glyph_ids,
    dw_face_table,   dw_release_table, dw_recommend,        dw_gdi_metrics,
    dw_gdi_glyphs,   dw_outline};

D2D_API HRESULT dw_create_face(IDWriteFactory *factory, DWRITE_FONT_FACE_TYPE type,
                               UINT32 count, IDWriteFontFile *const *files,
                               UINT32 index, DWRITE_FONT_SIMULATIONS sims,
                               IDWriteFontFace **out) {
  (void)factory;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (count != 1 || !files || !*files || index ||
      type != DWRITE_FONT_FACE_TYPE_TRUETYPE || (unsigned)sims > 3) {
    return E_INVALIDARG;
  }
  DwFace *f = (DwFace *)d2d_object(sizeof *f, &dw_face_methods, dw_face_iids);
  if (!f) {
    return E_OUTOFMEMORY;
  }
  f->base.destroy = dw_face_destroy;
  HRESULT hr = dw_open_data(*files, &f->font);
  if (FAILED(hr)) {
    d2d_release(f);
    return hr;
  }
  f->file = *files;
  IDWriteFontFile_AddRef(f->file);
  f->simulations = sims;
  ZrTtView data = f->font.data, head = zr_tt_table(data, "head"),
           os = zr_tt_table(data, "OS/2"), post = zr_tt_table(data, "post"),
           hhea = zr_tt_table(data, "hhea"), cmap = zr_tt_table(data, "cmap");
  for (int i = 0; i < zr_tt_u16(cmap, 2) && 4 + i * 8 <= cmap.n - 8; i++) {
    if (zr_tt_u32(cmap, 4 + i * 8) == 0x30000) {
      f->symbol = TRUE;
    }
  }
  DWRITE_FONT_METRICS *m = &f->metrics;
  int em = zr_tt_u16(head, 18);
  if (!em) {
    d2d_release(f);
    return DWRITE_E_FILEFORMAT;
  }
  m->designUnitsPerEm = em;
  if (os.n >= 78 && (zr_tt_u16(os, 62) & 128)) {
    m->ascent = zr_tt_s16(os, 68);
    m->descent = abs(zr_tt_s16(os, 70));
    m->lineGap = zr_tt_s16(os, 72);
  } else {
    m->ascent = os.n >= 78 ? zr_tt_u16(os, 74) : f->font.face.ascent;
    m->descent = os.n >= 78 ? zr_tt_u16(os, 76) : abs(f->font.face.descent);
    int gap = f->font.face.ascent - f->font.face.descent + zr_tt_s16(hhea, 8) -
              m->ascent - m->descent;
    m->lineGap = gap > 0 ? gap : 0;
  }
  m->capHeight = zr_tt_s16(os, 88);
  m->xHeight = zr_tt_s16(os, 86);
  if (!m->capHeight) {
    m->capHeight = em * 7 / 10;
  }
  if (!m->xHeight) {
    m->xHeight = em / 2;
  }
  m->underlinePosition = zr_tt_s16(post, 8);
  m->underlineThickness = zr_tt_u16(post, 10);
  m->strikethroughPosition = zr_tt_s16(os, 28);
  m->strikethroughThickness = zr_tt_u16(os, 26);
  if (!m->underlineThickness) {
    m->underlineThickness = em / 14;
  }
  if (!m->strikethroughThickness) {
    m->strikethroughThickness = em / 14;
  }
  *out = (IDWriteFontFace *)f;
  return S_OK;
}
#endif
