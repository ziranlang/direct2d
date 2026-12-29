/* Ordered OpenType feature lists and immutable number substitution descriptors. */
#ifndef ZIRAN_DWRITE_TYPOGRAPHY_H
#define ZIRAN_DWRITE_TYPOGRAPHY_H
#define DW_UNKNOWN(T)                                                                  \
  HRESULT (*QueryInterface)(T *, REFIID, void **);                                     \
  ULONG (*AddRef)(T *);                                                                \
  ULONG (*Release)(T *);
#define DW_OBJECT(T, name)                                                             \
  D2D_API HRESULT name##_query(T *self, REFIID id, void **out) {                       \
    return d2d_query(self, id, out);                                                   \
  }                                                                                    \
  D2D_API ULONG name##_add_ref(T *self) {                                              \
    return d2d_add_ref(self);                                                          \
  }                                                                                    \
  D2D_API ULONG name##_release(T *self) {                                              \
    return d2d_release(self);                                                          \
  }                                                                                    \
  static const IID *const name##_iids[] = {&IID_##T, NULL};

typedef struct IDWriteTypographyVtbl {
  DW_UNKNOWN(IDWriteTypography)
  HRESULT (*AddFontFeature)(IDWriteTypography *, DWRITE_FONT_FEATURE);
  UINT32 (*GetFontFeatureCount)(IDWriteTypography *);
  HRESULT (*GetFontFeature)(IDWriteTypography *, UINT32, DWRITE_FONT_FEATURE *);
} IDWriteTypographyVtbl;

#define IDWriteTypography_QueryInterface(t, id, o) (t)->lpVtbl->QueryInterface(t, id, o)
#define IDWriteTypography_AddRef(t) (t)->lpVtbl->AddRef(t)
#define IDWriteTypography_Release(t) (t)->lpVtbl->Release(t)
#define IDWriteTypography_AddFontFeature(t, v) (t)->lpVtbl->AddFontFeature(t, v)
#define IDWriteTypography_GetFontFeatureCount(t) (t)->lpVtbl->GetFontFeatureCount(t)
#define IDWriteTypography_GetFontFeature(t, i, v) (t)->lpVtbl->GetFontFeature(t, i, v)

typedef struct {
  D2dObject base;
  DWRITE_FONT_FEATURE *items;
  UINT32 count, capacity;
} DwTypography;
DW_OBJECT(IDWriteTypography, dw_typography)

D2D_API void dw_typography_destroy(void *self) {
  free(((DwTypography *)self)->items);
}

D2D_API HRESULT dw_typography_append(IDWriteTypography *self,
                                     DWRITE_FONT_FEATURE feature) {
  DwTypography *t = (DwTypography *)self;
  if (t->count == t->capacity) {
    if (t->capacity >= 0x10000000u) {
      return E_OUTOFMEMORY;
    }
    UINT32 n = t->capacity ? 2 * t->capacity : 4;
    DWRITE_FONT_FEATURE *items =
        (DWRITE_FONT_FEATURE *)realloc(t->items, n * sizeof *items);
    if (!items) {
      return E_OUTOFMEMORY;
    }
    t->items = items;
    t->capacity = n;
  }
  t->items[t->count++] = feature;
  return S_OK;
}

D2D_API UINT32 dw_typography_count(IDWriteTypography *self) {
  return ((DwTypography *)self)->count;
}

D2D_API HRESULT dw_typography_get(IDWriteTypography *self, UINT32 i,
                                  DWRITE_FONT_FEATURE *out) {
  DwTypography *t = (DwTypography *)self;
  if (!out || i >= t->count) {
    return E_INVALIDARG;
  }
  *out = t->items[i];
  return S_OK;
}

static const IDWriteTypographyVtbl dw_typography_methods = {
    dw_typography_query,  dw_typography_add_ref, dw_typography_release,
    dw_typography_append, dw_typography_count,   dw_typography_get};

D2D_API HRESULT dw_create_typography(IDWriteFactory *f, IDWriteTypography **out) {
  (void)f;
  if (!out) {
    return E_POINTER;
  }
  DwTypography *t =
      (DwTypography *)d2d_object(sizeof *t, &dw_typography_methods, dw_typography_iids);
  *out = (IDWriteTypography *)t;
  if (!t) {
    return E_OUTOFMEMORY;
  }
  t->base.destroy = dw_typography_destroy;
  return S_OK;
}

DW_OBJECT(IDWriteNumberSubstitution, dw_numbers)
static const IDWriteNumberSubstitutionVtbl dw_numbers_methods = {
    dw_numbers_query, dw_numbers_add_ref, dw_numbers_release};

typedef struct {
  D2dObject base;
  DWRITE_NUMBER_SUBSTITUTION_METHOD method;
  BOOL ignore_override;
  WCHAR *locale;
} DwNumbers;

D2D_API void dw_numbers_destroy(void *self) {
  free(((DwNumbers *)self)->locale);
}

D2D_API HRESULT dw_create_numbers(IDWriteFactory *f,
                                  DWRITE_NUMBER_SUBSTITUTION_METHOD method,
                                  const WCHAR *locale, BOOL ignore,
                                  IDWriteNumberSubstitution **out) {
  (void)f;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if ((unsigned)method > DWRITE_NUMBER_SUBSTITUTION_METHOD_TRADITIONAL ||
      (!locale && method != DWRITE_NUMBER_SUBSTITUTION_METHOD_NONE)) {
    return E_INVALIDARG;
  }
  DwNumbers *n =
      (DwNumbers *)d2d_object(sizeof *n, &dw_numbers_methods, dw_numbers_iids);
  if (!n) {
    return E_OUTOFMEMORY;
  }
  n->base.destroy = dw_numbers_destroy;
  n->method = method;
  n->ignore_override = ignore;
  if (locale) {
    n->locale = dw_wide_copy(locale);
    if (!n->locale) {
      d2d_release(n);
      return E_OUTOFMEMORY;
    }
  }
  *out = (IDWriteNumberSubstitution *)n;
  return S_OK;
}

/* Offscreen surfaces have no physical subpixel order or per-monitor settings. */
D2D_API HRESULT dw_default_params(IDWriteFactory *f, IDWriteRenderingParams **out) {
  return dw_create_params(f, 2, 0, 0, DWRITE_PIXEL_GEOMETRY_FLAT,
                          DWRITE_RENDERING_MODE_DEFAULT, out);
}

D2D_API HRESULT dw_monitor_params(IDWriteFactory *f, HMONITOR monitor,
                                  IDWriteRenderingParams **out) {
  if (monitor) {
    if (out) {
      *out = NULL;
    }
    return E_NOTIMPL;
  }
  return dw_default_params(f, out);
}
#endif
