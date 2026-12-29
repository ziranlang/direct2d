/* Rasterize a transformed TrueType glyph run into a device-space alpha mask. */
#ifndef ZIRAN_DWRITE_GLYPHS_H
#define ZIRAN_DWRITE_GLYPHS_H

typedef struct {
  INT32 left, top, right, bottom;
} RECT;

typedef struct IDWriteGlyphRunAnalysisVtbl {
  DW_UNKNOWN(IDWriteGlyphRunAnalysis)
  HRESULT (*GetAlphaTextureBounds)(IDWriteGlyphRunAnalysis *, DWRITE_TEXTURE_TYPE,
                                   RECT *);
  HRESULT (*CreateAlphaTexture)(IDWriteGlyphRunAnalysis *, DWRITE_TEXTURE_TYPE,
                                const RECT *, BYTE *, UINT32);
  HRESULT (*GetAlphaBlendParams)(IDWriteGlyphRunAnalysis *, IDWriteRenderingParams *,
                                 FLOAT *, FLOAT *, FLOAT *);
} IDWriteGlyphRunAnalysisVtbl;

#define IDWriteGlyphRunAnalysis_QueryInterface(self, a, b)                             \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteGlyphRunAnalysis_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteGlyphRunAnalysis_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteGlyphRunAnalysis_GetAlphaTextureBounds(self, a, b)                      \
  (self)->lpVtbl->GetAlphaTextureBounds(self, a, b)
#define IDWriteGlyphRunAnalysis_CreateAlphaTexture(self, a, b, c, d)                   \
  (self)->lpVtbl->CreateAlphaTexture(self, a, b, c, d)
#define IDWriteGlyphRunAnalysis_GetAlphaBlendParams(self, a, b, c, d)                  \
  (self)->lpVtbl->GetAlphaBlendParams(self, a, b, c, d)

typedef struct {
  D2dObject base;
  RECT bounds;
  DWRITE_TEXTURE_TYPE type;
  BYTE *pixels;
} DwAlpha;

D2D_API void dw_alpha_destroy(void *self) {
  free(((DwAlpha *)self)->pixels);
}

D2D_API HRESULT dw_alpha_bounds(IDWriteGlyphRunAnalysis *self, DWRITE_TEXTURE_TYPE type,
                                RECT *out) {
  DwAlpha *a = (DwAlpha *)self;
  if (!out || (unsigned)type > 1) {
    return E_INVALIDARG;
  }
  *out = (a->type == type) ? a->bounds : (RECT){0};
  return S_OK;
}

D2D_API HRESULT dw_alpha_texture(IDWriteGlyphRunAnalysis *self,
                                 DWRITE_TEXTURE_TYPE type, const RECT *r, BYTE *out,
                                 UINT32 size) {
  DwAlpha *a = (DwAlpha *)self;
  if (!r || !out || (unsigned)type > 1 || r->right < r->left || r->bottom < r->top) {
    return E_INVALIDARG;
  }
  UINT32 channels = type ? 3 : 1, w = (UINT32)r->right - (UINT32)r->left,
         h = (UINT32)r->bottom - (UINT32)r->top;
  if (w && h && (w > size / channels / h)) {
    return (HRESULT)0x8007007a;
  }
  if (a->type != type) {
    return (HRESULT)0x8898500b; /* DWRITE_E_UNSUPPORTEDOPERATION */
  }
  memset(out, 0, w * h * channels);
  RECT b = a->bounds;
  int left = r->left > b.left ? r->left : b.left,
      right = r->right < b.right ? r->right : b.right,
      top = r->top > b.top ? r->top : b.top,
      bottom = r->bottom < b.bottom ? r->bottom : b.bottom;
  if (left >= right) {
    return S_OK;
  }
  for (int y = top; y < bottom; ++y) {
    UINT32 dst = ((UINT32)y - (UINT32)r->top) * w + (UINT32)left - (UINT32)r->left;
    UINT32 src = (UINT32)(y - b.top) * (b.right - b.left) + (left - b.left);
    memcpy(out + dst * channels, a->pixels + src * channels, (right - left) * channels);
  }
  return S_OK;
}

D2D_API HRESULT dw_alpha_params(IDWriteGlyphRunAnalysis *self,
                                IDWriteRenderingParams *rp, FLOAT *gamma,
                                FLOAT *contrast, FLOAT *level) {
  (void)self;
  if (!rp || !gamma || !contrast || !level) {
    return E_INVALIDARG;
  }
  *gamma = IDWriteRenderingParams_GetGamma(rp);
  *contrast = IDWriteRenderingParams_GetEnhancedContrast(rp);
  *level = IDWriteRenderingParams_GetClearTypeLevel(rp);
  return S_OK;
}

D2D_API HRESULT dw_run_path(const DWRITE_GLYPH_RUN *run, FLOAT dpi,
                            const DWRITE_MATRIX *matrix, FLOAT x, FLOAT y,
                            ZrTtPath *path) {
  if (!run || !run->fontFace || !run->glyphIndices || !(run->fontEmSize > 0) ||
      !(dpi > 0)) {
    return E_INVALIDARG;
  }
  if (run->fontFace->lpVtbl != &dw_face_methods || run->isSideways) {
    return E_NOTIMPL;
  }
  DwFace *face = (DwFace *)run->fontFace;
  FLOAT scale = run->fontEmSize / face->metrics.designUnitsPerEm;
  DWRITE_MATRIX m = {1, 0, 0, 1, 0, 0};
  if (matrix) {
    m = *matrix;
  }
  BOOL rtl = run->bidiLevel & 1;
  path->flatness = 0.125f;
  for (UINT32 i = 0; i < run->glyphCount; ++i) {
    UINT16 id = run->glyphIndices[i];
    FLOAT advance;
    if (run->glyphAdvances) {
      advance = run->glyphAdvances[i];
    } else {
      DWRITE_GLYPH_METRICS gm;
      HRESULT hr =
          IDWriteFontFace_GetDesignGlyphMetrics(run->fontFace, &id, 1, &gm, FALSE);
      if (FAILED(hr)) {
        return hr;
      }
      advance = gm.advanceWidth * scale;
    }
    if (rtl) {
      x -= advance;
    }
    FLOAT ax = x, ay = y;
    if (run->glyphOffsets) {
      ax += (rtl ? -1 : 1) * run->glyphOffsets[i].advanceOffset;
      ay -= run->glyphOffsets[i].ascenderOffset;
    }
    ZrTtMatrix local = {dpi * m.m11 * scale,
                        dpi * m.m12 * scale,
                        -dpi * m.m21 * scale,
                        -dpi * m.m22 * scale,
                        dpi * (ax * m.m11 + ay * m.m21 + m.dx),
                        dpi * (ax * m.m12 + ay * m.m22 + m.dy)};
    path->parts = 0;
    if (!zr_tt_path(&face->font.face, id, path, local, 0)) {
      return E_INVALIDARG;
    }
    if (!rtl) {
      x += advance;
    }
  }
  return S_OK;
}

D2D_API HRESULT dw_alpha_render(DwAlpha *a, ZrTtPath *path) {
  if (!path->count) {
    return S_OK;
  }
  FLOAT left = 1e8f, top = 1e8f, right = -1e8f, bottom = -1e8f;
  for (int i = 0; i < path->count; ++i) {
    ZrTtSegment e = path->edges[i];
    if (!(fabs(e.x0) < 1e8 && fabs(e.y0) < 1e8 && fabs(e.x1) < 1e8 &&
          fabs(e.y1) < 1e8)) {
      return E_INVALIDARG;
    }
    left = fmin(left, fmin(e.x0, e.x1));
    top = fmin(top, fmin(e.y0, e.y1));
    right = fmax(right, fmax(e.x0, e.x1));
    bottom = fmax(bottom, fmax(e.y0, e.y1));
  }
  RECT b = {(int)floor(left), (int)floor(top), (int)ceil(right), (int)ceil(bottom)};
  int channels = a->type ? 3 : 1;
  int w = (b.right - b.left) * channels, h = b.bottom - b.top;
  if (!w || !h) {
    return S_OK;
  }
  if (w > 2147483647 / h) {
    return E_OUTOFMEMORY;
  }
  for (int i = 0; i < path->count; ++i) {
    ZrTtSegment *e = &path->edges[i];
    e->x0 = (e->x0 - b.left) * channels;
    e->x1 = (e->x1 - b.left) * channels;
    e->y0 -= b.top;
    e->y1 -= b.top;
  }
  a->pixels = (BYTE *)malloc(w * h);
  if (!a->pixels) {
    return E_OUTOFMEMORY;
  }
  ZrTtMask mask = {a->pixels, 0, 0, w, h, 0};
  if (!zr_tt_coverage(path, &mask)) {
    return E_OUTOFMEMORY;
  }
  if (channels == 1) {
    for (int i = 0; i < w * h; ++i) {
      a->pixels[i] = a->pixels[i] >= 128 ? 255 : 0;
    }
  }
  a->bounds = b;
  return S_OK;
}
DW_OBJECT(IDWriteGlyphRunAnalysis, dw_alpha)
static const IDWriteGlyphRunAnalysisVtbl dw_alpha_methods = {
    dw_alpha_query,  dw_alpha_add_ref, dw_alpha_release,
    dw_alpha_bounds, dw_alpha_texture, dw_alpha_params};

D2D_API HRESULT dw_create_alpha(IDWriteFactory *factory, const DWRITE_GLYPH_RUN *run,
                                FLOAT dpi, const DWRITE_MATRIX *matrix,
                                DWRITE_RENDERING_MODE mode,
                                DWRITE_MEASURING_MODE measure, FLOAT x, FLOAT y,
                                IDWriteGlyphRunAnalysis **out) {
  (void)factory;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (mode <= DWRITE_RENDERING_MODE_DEFAULT || mode >= DWRITE_RENDERING_MODE_OUTLINE ||
      (unsigned)measure > DWRITE_MEASURING_MODE_GDI_NATURAL) {
    return E_INVALIDARG;
  }
  DwAlpha *a = (DwAlpha *)d2d_object(sizeof *a, &dw_alpha_methods, dw_alpha_iids);
  if (!a) {
    return E_OUTOFMEMORY;
  }
  a->base.destroy = dw_alpha_destroy;
  a->type = mode == DWRITE_RENDERING_MODE_ALIASED ? DWRITE_TEXTURE_ALIASED_1x1
                                                  : DWRITE_TEXTURE_CLEARTYPE_3x1;
  ZrTtPath path = {0};
  HRESULT hr = dw_run_path(run, dpi, matrix, x, y, &path);
  if (SUCCEEDED(hr)) {
    hr = dw_alpha_render(a, &path);
  }
  free(path.edges);
  if (FAILED(hr)) {
    d2d_release(a);
    return hr;
  }
  *out = (IDWriteGlyphRunAnalysis *)a;
  return S_OK;
}

/* Emit the flattened TrueType contours in baseline-relative coordinates. */
D2D_API HRESULT dw_outline(IDWriteFontFace *face, FLOAT em, const UINT16 *ids,
                           const FLOAT *adv, const DWRITE_GLYPH_OFFSET *offset,
                           UINT32 n, BOOL sideways, BOOL rtl,
                           IDWriteGeometrySink *sink) {
  if (!sink) {
    return E_INVALIDARG;
  }
  DWRITE_GLYPH_RUN run = {face, em, n, ids, adv, offset, sideways, (UINT32)rtl};
  ZrTtPath path = {0};
  HRESULT hr = dw_run_path(&run, 1, NULL, 0, 0, &path);
  if (SUCCEEDED(hr)) {
    ID2D1SimplifiedGeometrySink_SetFillMode(sink, D2D1_FILL_MODE_WINDING);
    int open = 0;
    D2D1_POINT_2F first = {0};
    for (int i = 0; i < path.count; ++i) {
      ZrTtSegment e = path.edges[i];
      if (!open) {
        first = (D2D1_POINT_2F){e.x0, e.y0};
        ID2D1SimplifiedGeometrySink_BeginFigure(sink, first, D2D1_FIGURE_BEGIN_FILLED);
        open = 1;
      }
      if ((e.x1 == first.x && e.y1 == first.y)) {
        ID2D1SimplifiedGeometrySink_EndFigure(sink, D2D1_FIGURE_END_CLOSED);
        open = 0;
      } else {
        D2D1_POINT_2F pt = {e.x1, e.y1};
        ID2D1SimplifiedGeometrySink_AddLines(sink, &pt, 1);
      }
    }
    if (open) {
      ID2D1SimplifiedGeometrySink_EndFigure(sink, D2D1_FIGURE_END_CLOSED);
    }
  }
  free(path.edges);
  return hr;
}
#endif
