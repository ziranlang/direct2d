/* A memory DC owns a top-down 32-bit DIB. COLORREF uses red in the low byte. */
#ifndef ZIRAN_DIRECTWRITE_GDI_H
#define ZIRAN_DIRECTWRITE_GDI_H
typedef DWORD COLORREF;

typedef struct {
  INT32 cx, cy;
} SIZE;

#define LF_FACESIZE 32

typedef struct {
  INT32 lfHeight, lfWidth, lfEscapement, lfOrientation, lfWeight;
  BYTE lfItalic, lfUnderline, lfStrikeOut, lfCharSet, lfOutPrecision, lfClipPrecision,
      lfQuality, lfPitchAndFamily;
  WCHAR lfFaceName[LF_FACESIZE];
} LOGFONTW;

#define DWRITE_E_NOFONT ((HRESULT)0x88985002)

typedef struct DgFontHandle {
  LOGFONTW description;
  UINT32 selections;
} *HFONT;

typedef void *HGDIOBJ;

typedef struct DwMemoryDC {
  SIZE size;
  BYTE *pixels;
  HFONT selected;
  IDWriteFontFace *face;
} DwMemoryDC;

typedef DwMemoryDC *HDC;

typedef struct IDWriteBitmapRenderTargetVtbl {
  DW_UNKNOWN(IDWriteBitmapRenderTarget)
  HRESULT (*DrawGlyphRun)(IDWriteBitmapRenderTarget *, FLOAT, FLOAT,
                          DWRITE_MEASURING_MODE, const DWRITE_GLYPH_RUN *,
                          IDWriteRenderingParams *, COLORREF, RECT *);
  HDC (*GetMemoryDC)(IDWriteBitmapRenderTarget *);
  FLOAT (*GetPixelsPerDip)(IDWriteBitmapRenderTarget *);
  HRESULT (*SetPixelsPerDip)(IDWriteBitmapRenderTarget *, FLOAT);
  HRESULT (*GetCurrentTransform)(IDWriteBitmapRenderTarget *, DWRITE_MATRIX *);
  HRESULT (*SetCurrentTransform)(IDWriteBitmapRenderTarget *, const DWRITE_MATRIX *);
  HRESULT (*GetSize)(IDWriteBitmapRenderTarget *, SIZE *);
  HRESULT (*Resize)(IDWriteBitmapRenderTarget *, UINT32, UINT32);
} IDWriteBitmapRenderTargetVtbl;

#define IDWriteBitmapRenderTarget_QueryInterface(self, a, b)                           \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteBitmapRenderTarget_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteBitmapRenderTarget_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteBitmapRenderTarget_DrawGlyphRun(self, a, b, c, d, e, f, g)              \
  (self)->lpVtbl->DrawGlyphRun(self, a, b, c, d, e, f, g)
#define IDWriteBitmapRenderTarget_GetMemoryDC(self) (self)->lpVtbl->GetMemoryDC(self)
#define IDWriteBitmapRenderTarget_GetPixelsPerDip(self)                                \
  (self)->lpVtbl->GetPixelsPerDip(self)
#define IDWriteBitmapRenderTarget_SetPixelsPerDip(self, a)                             \
  (self)->lpVtbl->SetPixelsPerDip(self, a)
#define IDWriteBitmapRenderTarget_GetCurrentTransform(self, a)                         \
  (self)->lpVtbl->GetCurrentTransform(self, a)
#define IDWriteBitmapRenderTarget_SetCurrentTransform(self, a)                         \
  (self)->lpVtbl->SetCurrentTransform(self, a)
#define IDWriteBitmapRenderTarget_GetSize(self, a) (self)->lpVtbl->GetSize(self, a)
#define IDWriteBitmapRenderTarget_Resize(self, a, b) (self)->lpVtbl->Resize(self, a, b)

typedef struct IDWriteGdiInteropVtbl {
  DW_UNKNOWN(IDWriteGdiInterop)
  HRESULT (*ConvertFontToLOGFONT)(IDWriteGdiInterop *, IDWriteFont *, LOGFONTW *,
                                  BOOL *);
  HRESULT (*ConvertFontFaceToLOGFONT)(IDWriteGdiInterop *, IDWriteFontFace *,
                                      LOGFONTW *);
  HRESULT (*CreateBitmapRenderTarget)(IDWriteGdiInterop *, HDC, UINT32, UINT32,
                                      IDWriteBitmapRenderTarget **);
  HRESULT (*CreateFontFromLOGFONT)(IDWriteGdiInterop *, const LOGFONTW *,
                                   IDWriteFont **);
  HRESULT (*CreateFontFaceFromHdc)(IDWriteGdiInterop *, HDC, IDWriteFontFace **);
} IDWriteGdiInteropVtbl;

#define IDWriteGdiInterop_CreateFontFromLOGFONT(self, a, b)                            \
  (self)->lpVtbl->CreateFontFromLOGFONT(self, a, b)
#define IDWriteGdiInterop_CreateFontFaceFromHdc(self, a, b)                            \
  (self)->lpVtbl->CreateFontFaceFromHdc(self, a, b)

#define IDWriteGdiInterop_QueryInterface(self, a, b)                                   \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteGdiInterop_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteGdiInterop_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteGdiInterop_ConvertFontToLOGFONT(self, a, b, c)                          \
  (self)->lpVtbl->ConvertFontToLOGFONT(self, a, b, c)
#define IDWriteGdiInterop_ConvertFontFaceToLOGFONT(self, a, b)                         \
  (self)->lpVtbl->ConvertFontFaceToLOGFONT(self, a, b)
#define IDWriteGdiInterop_CreateBitmapRenderTarget(self, a, b, c, d)                   \
  (self)->lpVtbl->CreateBitmapRenderTarget(self, a, b, c, d)

D2D_API HRESULT dg_from_logfont(IDWriteGdiInterop *interop, const LOGFONTW *lf,
                                IDWriteFont **out) {
  (void)interop;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!lf) {
    return E_INVALIDARG;
  }
  WCHAR name[LF_FACESIZE + 1];
  memcpy(name, lf->lfFaceName, sizeof lf->lfFaceName);
  name[LF_FACESIZE] = 0;
  IDWriteFontCollection *collection = NULL;
  HRESULT hr = dw_system_collection(NULL, &collection, FALSE);
  if (FAILED(hr)) {
    return hr;
  }
  UINT32 index;
  BOOL found;
  hr = IDWriteFontCollection_FindFamilyName(collection, name, &index, &found);
  if (SUCCEEDED(hr) && !found) {
    hr = DWRITE_E_NOFONT;
  }
  if (SUCCEEDED(hr)) {
    IDWriteFontFamily *family = NULL;
    hr = IDWriteFontCollection_GetFontFamily(collection, index, &family);
    if (SUCCEEDED(hr)) {
      int weight = lf->lfWeight <= 0 ? 400 : lf->lfWeight > 999 ? 999 : lf->lfWeight;
      hr = IDWriteFontFamily_GetFirstMatchingFont(
          family, (DWRITE_FONT_WEIGHT)weight, DWRITE_FONT_STRETCH_NORMAL,
          lf->lfItalic ? DWRITE_FONT_STYLE_ITALIC : DWRITE_FONT_STYLE_NORMAL, out);
      IDWriteFontFamily_Release(family);
    }
  }
  IDWriteFontCollection_Release(collection);
  return hr;
}

D2D_API HFONT CreateFontIndirectW(const LOGFONTW *lf) {
  if (!lf) {
    return NULL;
  }
  HFONT font = (HFONT)calloc(1, sizeof *font);
  if (font) {
    font->description = *lf;
  }
  return font;
}

D2D_API BOOL DeleteObject(HGDIOBJ object) {
  HFONT font = (HFONT)object;
  if (!font || font->selections) {
    return FALSE;
  }
  free(font);
  return TRUE;
}

D2D_API void dg_deselect(HDC dc) {
  if (dc->selected) {
    dc->selected->selections--;
    IDWriteFontFace_Release(dc->face);
    dc->selected = NULL;
    dc->face = NULL;
  }
}

/* Resolve the physical face at selection time. A font resource may be
 * removed before DirectWrite asks the memory DC for its selected face. */
D2D_API HGDIOBJ SelectObject(HDC dc, HGDIOBJ object) {
  if (!dc) {
    return NULL;
  }
  HFONT selected = (HFONT)object;
  HFONT old = dc->selected;
  IDWriteFontFace *face = NULL;
  if (selected) {
    IDWriteFont *font = NULL;
    if (FAILED(dg_from_logfont(NULL, &selected->description, &font))) {
      return NULL;
    }
    HRESULT hr = IDWriteFont_CreateFontFace(font, &face);
    IDWriteFont_Release(font);
    if (FAILED(hr)) {
      return NULL;
    }
    selected->selections++;
  }
  dg_deselect(dc);
  dc->selected = selected;
  dc->face = face;
  return old;
}

D2D_API HRESULT dg_from_dc(IDWriteGdiInterop *interop, HDC dc, IDWriteFontFace **out) {
  (void)interop;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!dc) {
    return E_INVALIDARG;
  }
  if (!dc->face) {
    return DWRITE_E_NOFONT;
  }
  IDWriteFontFace_AddRef(dc->face);
  *out = dc->face;
  return S_OK;
}

D2D_API BYTE *dg_pixel(HDC dc, int x, int y) {
  if (!dc || x < 0 || y < 0 || x >= dc->size.cx || y >= dc->size.cy) {
    return NULL;
  }
  return dc->pixels + 4 * ((size_t)y * dc->size.cx + x);
}

D2D_API COLORREF GetPixel(HDC dc, int x, int y) {
  BYTE *p = dg_pixel(dc, x, y);
  return p ? (COLORREF)(p[2] + 256 * p[1] + 65536 * p[0]) : 0xffffffffu;
}

D2D_API COLORREF SetPixel(HDC dc, int x, int y, COLORREF c) {
  BYTE *p = dg_pixel(dc, x, y);
  if (!p) {
    return 0xffffffffu;
  }
  p[0] = c >> 16;
  p[1] = c >> 8;
  p[2] = c;
  p[3] = 255;
  return c & 0xffffffu;
}

typedef struct {
  D2dObject base;
  DwMemoryDC dc;
  DWRITE_MATRIX transform;
  FLOAT scale;
} DgBitmap;

D2D_API void dg_destroy(void *self) {
  HDC dc = &((DgBitmap *)self)->dc;
  dg_deselect(dc);
  free(dc->pixels);
}

D2D_API HDC dg_dc(IDWriteBitmapRenderTarget *t) {
  return &((DgBitmap *)t)->dc;
}

D2D_API FLOAT dg_scale(IDWriteBitmapRenderTarget *t) {
  return ((DgBitmap *)t)->scale;
}

D2D_API HRESULT dg_set_scale(IDWriteBitmapRenderTarget *t, FLOAT scale) {
  if (!(scale > 0)) {
    return E_INVALIDARG;
  }
  ((DgBitmap *)t)->scale = scale;
  return S_OK;
}

D2D_API HRESULT dg_matrix(IDWriteBitmapRenderTarget *t, DWRITE_MATRIX *m) {
  if (!m) {
    return E_INVALIDARG;
  }
  *m = ((DgBitmap *)t)->transform;
  return S_OK;
}

D2D_API HRESULT dg_set_matrix(IDWriteBitmapRenderTarget *t, const DWRITE_MATRIX *m) {
  ((DgBitmap *)t)->transform = m ? *m : (DWRITE_MATRIX){1, 0, 0, 1, 0, 0};
  return S_OK;
}

D2D_API HRESULT dg_size(IDWriteBitmapRenderTarget *t, SIZE *size) {
  if (!size) {
    return E_INVALIDARG;
  }
  *size = dg_dc(t)->size;
  return S_OK;
}

D2D_API HRESULT dg_resize(IDWriteBitmapRenderTarget *t, UINT32 w, UINT32 h) {
  HDC dc = dg_dc(t);
  if (w > 0x7fffffff || h > 0x7fffffff || (w && h > 0x3fffffffu / w)) {
    return E_OUTOFMEMORY;
  }
  if ((UINT32)dc->size.cx == w && (UINT32)dc->size.cy == h) {
    return S_OK;
  }
  BYTE *pixels = w && h ? (BYTE *)calloc(w * h, 4) : NULL;
  if (w && h && !pixels) {
    return E_OUTOFMEMORY;
  }
  free(dc->pixels);
  dc->pixels = pixels;
  dc->size = (SIZE){(INT32)w, (INT32)h};
  return S_OK;
}

D2D_API HRESULT dg_draw(IDWriteBitmapRenderTarget *t, FLOAT x, FLOAT y,
                        DWRITE_MEASURING_MODE measure, const DWRITE_GLYPH_RUN *run,
                        IDWriteRenderingParams *params, COLORREF ink, RECT *out) {
  if (!params) {
    return E_INVALIDARG;
  }
  DWRITE_RENDERING_MODE mode = IDWriteRenderingParams_GetRenderingMode(params);
  if (mode == DWRITE_RENDERING_MODE_DEFAULT) {
    mode = DWRITE_RENDERING_MODE_NATURAL;
  }
  DgBitmap *b = (DgBitmap *)t;
  IDWriteGlyphRunAnalysis *a = NULL;
  HRESULT hr =
      dw_create_alpha(NULL, run, b->scale, &b->transform, mode, measure, x, y, &a);
  if (FAILED(hr)) {
    return hr;
  }
  DwAlpha *mask = (DwAlpha *)a;
  RECT r = mask->bounds;
  if (out) {
    *out = r;
  }
  HDC dc = &b->dc;
  for (int row = r.top < 0 ? 0 : r.top; row < r.bottom && row < dc->size.cy; ++row) {
    for (int col = r.left < 0 ? 0 : r.left; col < r.right && col < dc->size.cx; ++col) {
      UINT32 i = (UINT32)(row - r.top) * (r.right - r.left) + (col - r.left);
      BYTE *p = dg_pixel(dc, col, row);
      for (int k = 0; k < 3; k++) {
        unsigned alpha = mask->type ? mask->pixels[i * 3 + k] : mask->pixels[i];
        unsigned channel = (ink >> (8 * k)) & 255;
        p[2 - k] = (BYTE)((alpha * channel + (255 - alpha) * p[2 - k] + 127) / 255);
      }
    }
  }
  IDWriteGlyphRunAnalysis_Release(a);
  return S_OK;
}
DW_OBJECT(IDWriteBitmapRenderTarget, dg_target)
static const IDWriteBitmapRenderTargetVtbl dg_target_methods = {
    dg_target_query, dg_target_add_ref, dg_target_release, dg_draw, dg_dc,    dg_scale,
    dg_set_scale,    dg_matrix,         dg_set_matrix,     dg_size, dg_resize};

D2D_API HRESULT dg_create(IDWriteGdiInterop *g, HDC dc, UINT32 w, UINT32 h,
                          IDWriteBitmapRenderTarget **out) {
  (void)g;
  (void)dc;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  DgBitmap *b = (DgBitmap *)d2d_object(sizeof *b, &dg_target_methods, dg_target_iids);
  if (!b) {
    return E_OUTOFMEMORY;
  }
  b->base.destroy = dg_destroy;
  b->scale = 1;
  IDWriteBitmapRenderTarget *t = (IDWriteBitmapRenderTarget *)b;
  dg_set_matrix(t, NULL);
  HRESULT hr = dg_resize(t, w, h);
  if (FAILED(hr)) {
    d2d_release(b);
    return hr;
  }
  *out = t;
  return S_OK;
}

D2D_API HRESULT dg_face(IDWriteGdiInterop *g, IDWriteFontFace *face, LOGFONTW *lf) {
  (void)g;
  if (!face || !lf) {
    return E_INVALIDARG;
  }
  if (face->lpVtbl != &dw_face_methods) {
    return E_NOTIMPL;
  }
  DwFace *f = (DwFace *)face;
  IDWriteLocalizedStrings *names = NULL;
  HRESULT hr = dw_names(f, 1, &names);
  if (hr != S_OK) {
    return hr;
  }
  const WCHAR *name = ((DwStrings *)names)->names[0].value;
  memset(lf, 0, sizeof *lf);
  for (int i = 0; i < LF_FACESIZE - 1 && name[i]; i++) {
    lf->lfFaceName[i] = name[i];
  }
  d2d_release(names);
  ZrTtView os = zr_tt_table(f->font.data, "OS/2");
  int w = zr_tt_u16(os, 4);
  lf->lfWeight = (f->simulations & DWRITE_FONT_SIMULATIONS_BOLD) ? 700 : w ? w : 400;
  lf->lfItalic =
      (zr_tt_u16(os, 62) & 1) || (f->simulations & DWRITE_FONT_SIMULATIONS_OBLIQUE);
  lf->lfCharSet = f->symbol ? 2 : 1;
  lf->lfOutPrecision = 8;
  return S_OK;
}

D2D_API HRESULT dg_font(IDWriteGdiInterop *g, IDWriteFont *font, LOGFONTW *lf,
                        BOOL *system) {
  if (!font || !system) {
    return E_INVALIDARG;
  }
  IDWriteFontFace *face = NULL;
  HRESULT hr = IDWriteFont_CreateFontFace(font, &face);
  if (FAILED(hr)) {
    return hr;
  }
  hr = dg_face(g, face, lf);
  IDWriteFontFace_Release(face);
  if (SUCCEEDED(hr)) {
    lf->lfWeight = IDWriteFont_GetWeight(font);
    lf->lfItalic = IDWriteFont_GetStyle(font) != DWRITE_FONT_STYLE_NORMAL;
    *system = font->lpVtbl == &dw_font_methods && ((DwFont *)font)->owner->system;
  }
  return hr;
}
DW_OBJECT(IDWriteGdiInterop, dg_interop)
static const IDWriteGdiInteropVtbl dg_interop_methods = {
    dg_interop_query, dg_interop_add_ref, dg_interop_release, dg_font,
    dg_face,          dg_create,          dg_from_logfont,    dg_from_dc};

D2D_API HRESULT dw_get_gdi(IDWriteFactory *f, IDWriteGdiInterop **out) {
  (void)f;
  if (!out) {
    return E_POINTER;
  }
  *out = (IDWriteGdiInterop *)d2d_object(sizeof(D2dObject), &dg_interop_methods,
                                         dg_interop_iids);
  return *out ? S_OK : E_OUTOFMEMORY;
}
#endif
