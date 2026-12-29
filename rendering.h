/* Immutable DirectWrite rendering parameters shared by targets and state blocks. */
#ifndef ZIRAN_DWRITE_RENDERING_H
#define ZIRAN_DWRITE_RENDERING_H

typedef enum {
  DWRITE_PIXEL_GEOMETRY_FLAT,
  DWRITE_PIXEL_GEOMETRY_RGB,
  DWRITE_PIXEL_GEOMETRY_BGR
} DWRITE_PIXEL_GEOMETRY;

typedef enum {
  DWRITE_RENDERING_MODE_DEFAULT,
  DWRITE_RENDERING_MODE_ALIASED,
  DWRITE_RENDERING_MODE_GDI_CLASSIC,
  DWRITE_RENDERING_MODE_GDI_NATURAL,
  DWRITE_RENDERING_MODE_NATURAL,
  DWRITE_RENDERING_MODE_NATURAL_SYMMETRIC,
  DWRITE_RENDERING_MODE_OUTLINE
} DWRITE_RENDERING_MODE;

static const IID IID_IDWriteRenderingParams = {
    0x2f0da53a, 0x2add, 0x47cd, {0x82, 0xee, 0xd9, 0xec, 0x34, 0x68, 0x8e, 0x75}};
typedef struct IDWriteRenderingParams IDWriteRenderingParams;

typedef struct IDWriteRenderingParamsVtbl {
  HRESULT (*QueryInterface)(IDWriteRenderingParams *, REFIID, void **);
  ULONG (*AddRef)(IDWriteRenderingParams *);
  ULONG (*Release)(IDWriteRenderingParams *);
  FLOAT (*GetGamma)(IDWriteRenderingParams *);
  FLOAT (*GetEnhancedContrast)(IDWriteRenderingParams *);
  FLOAT (*GetClearTypeLevel)(IDWriteRenderingParams *);
  DWRITE_PIXEL_GEOMETRY (*GetPixelGeometry)(IDWriteRenderingParams *);
  DWRITE_RENDERING_MODE (*GetRenderingMode)(IDWriteRenderingParams *);
} IDWriteRenderingParamsVtbl;

struct IDWriteRenderingParams {
  const IDWriteRenderingParamsVtbl *lpVtbl;
};

typedef struct {
  D2dObject base;
  FLOAT gamma, contrast, level;
  DWRITE_PIXEL_GEOMETRY geometry;
  DWRITE_RENDERING_MODE mode;
} DwParams;

#define IDWriteRenderingParams_QueryInterface(t, a, b)                                 \
  (t)->lpVtbl->QueryInterface(t, a, b)
#define IDWriteRenderingParams_AddRef(t) (t)->lpVtbl->AddRef(t)
#define IDWriteRenderingParams_Release(t) (t)->lpVtbl->Release(t)

D2D_API HRESULT dw_params_query(IDWriteRenderingParams *p, REFIID iid, void **out) {
  return d2d_query(p, iid, out);
}

D2D_API ULONG dw_params_add_ref(IDWriteRenderingParams *p) {
  return d2d_add_ref(p);
}

D2D_API ULONG dw_params_release(IDWriteRenderingParams *p) {
  return d2d_release(p);
}

#define IDWriteRenderingParams_GetGamma(t) (t)->lpVtbl->GetGamma(t)

D2D_API FLOAT dw_params_gamma(IDWriteRenderingParams *p) {
  return ((DwParams *)p)->gamma;
}

#define IDWriteRenderingParams_GetEnhancedContrast(t)                                  \
  (t)->lpVtbl->GetEnhancedContrast(t)

D2D_API FLOAT dw_params_contrast(IDWriteRenderingParams *p) {
  return ((DwParams *)p)->contrast;
}

#define IDWriteRenderingParams_GetClearTypeLevel(t) (t)->lpVtbl->GetClearTypeLevel(t)

D2D_API FLOAT dw_params_level(IDWriteRenderingParams *p) {
  return ((DwParams *)p)->level;
}

#define IDWriteRenderingParams_GetPixelGeometry(t) (t)->lpVtbl->GetPixelGeometry(t)

D2D_API DWRITE_PIXEL_GEOMETRY dw_params_geometry(IDWriteRenderingParams *p) {
  return ((DwParams *)p)->geometry;
}

#define IDWriteRenderingParams_GetRenderingMode(t) (t)->lpVtbl->GetRenderingMode(t)

D2D_API DWRITE_RENDERING_MODE dw_params_mode(IDWriteRenderingParams *p) {
  return ((DwParams *)p)->mode;
}

static const IDWriteRenderingParamsVtbl dw_params_methods = {
    dw_params_query,    dw_params_add_ref, dw_params_release,  dw_params_gamma,
    dw_params_contrast, dw_params_level,   dw_params_geometry, dw_params_mode};
static const IID *const dw_params_iids[] = {&IID_IDWriteRenderingParams, NULL};

D2D_API HRESULT dw_create_params(IDWriteFactory *factory, FLOAT gamma, FLOAT contrast,
                                 FLOAT level, DWRITE_PIXEL_GEOMETRY geometry,
                                 DWRITE_RENDERING_MODE mode,
                                 IDWriteRenderingParams **out) {
  (void)factory;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (gamma <= 0 || contrast < 0 || level < 0 || level > 1 ||
      (unsigned)geometry > DWRITE_PIXEL_GEOMETRY_BGR ||
      (unsigned)mode > DWRITE_RENDERING_MODE_OUTLINE) {
    return E_INVALIDARG;
  }
  DwParams *p = (DwParams *)d2d_object(sizeof *p, &dw_params_methods, dw_params_iids);
  if (!p) {
    return E_OUTOFMEMORY;
  }
  p->gamma = gamma;
  p->contrast = contrast;
  p->level = level;
  p->geometry = geometry;
  p->mode = mode;
  *out = (IDWriteRenderingParams *)p;
  return S_OK;
}
#endif
