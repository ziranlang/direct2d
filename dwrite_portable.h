/* Portable DirectWrite 1.0 subset: the factory and text formats. Text
 * layout, fonts and glyph rendering come in a later milestone.
 * Declarations follow the Microsoft documentation. */
#ifndef ZIRAN_DWRITE_PORTABLE_H
#define ZIRAN_DWRITE_PORTABLE_H

#include "com.h"

typedef enum {
  DWRITE_FACTORY_TYPE_SHARED = 0,
  DWRITE_FACTORY_TYPE_ISOLATED = 1
} DWRITE_FACTORY_TYPE;

typedef enum {
  DWRITE_FONT_WEIGHT_THIN = 100,
  DWRITE_FONT_WEIGHT_LIGHT = 300,
  DWRITE_FONT_WEIGHT_NORMAL = 400,
  DWRITE_FONT_WEIGHT_MEDIUM = 500,
  DWRITE_FONT_WEIGHT_SEMI_BOLD = 600,
  DWRITE_FONT_WEIGHT_BOLD = 700,
  DWRITE_FONT_WEIGHT_BLACK = 900
} DWRITE_FONT_WEIGHT;

typedef enum {
  DWRITE_FONT_STYLE_NORMAL = 0,
  DWRITE_FONT_STYLE_OBLIQUE = 1,
  DWRITE_FONT_STYLE_ITALIC = 2
} DWRITE_FONT_STYLE;

typedef enum {
  DWRITE_FONT_STRETCH_UNDEFINED = 0,
  DWRITE_FONT_STRETCH_CONDENSED = 3,
  DWRITE_FONT_STRETCH_NORMAL = 5,
  DWRITE_FONT_STRETCH_EXPANDED = 7,
  DWRITE_FONT_STRETCH_ULTRA_EXPANDED = 9
} DWRITE_FONT_STRETCH;

typedef enum {
  DWRITE_TEXT_ALIGNMENT_LEADING = 0,
  DWRITE_TEXT_ALIGNMENT_TRAILING = 1,
  DWRITE_TEXT_ALIGNMENT_CENTER = 2,
  DWRITE_TEXT_ALIGNMENT_JUSTIFIED = 3
} DWRITE_TEXT_ALIGNMENT;

typedef enum {
  DWRITE_PARAGRAPH_ALIGNMENT_NEAR = 0,
  DWRITE_PARAGRAPH_ALIGNMENT_FAR = 1,
  DWRITE_PARAGRAPH_ALIGNMENT_CENTER = 2
} DWRITE_PARAGRAPH_ALIGNMENT;

typedef enum {
  DWRITE_WORD_WRAPPING_WRAP = 0,
  DWRITE_WORD_WRAPPING_NO_WRAP = 1
} DWRITE_WORD_WRAPPING;

typedef enum {
  DWRITE_READING_DIRECTION_LEFT_TO_RIGHT = 0,
  DWRITE_READING_DIRECTION_RIGHT_TO_LEFT = 1
} DWRITE_READING_DIRECTION;

typedef enum { DWRITE_FLOW_DIRECTION_TOP_TO_BOTTOM = 0 } DWRITE_FLOW_DIRECTION;

typedef enum {
  DWRITE_LINE_SPACING_METHOD_DEFAULT = 0,
  DWRITE_LINE_SPACING_METHOD_UNIFORM = 1
} DWRITE_LINE_SPACING_METHOD;

static const IID IID_IDWriteFactory = {
    0xb859ee5a, 0xd838, 0x4b5b, {0xa2, 0xe8, 0x1a, 0xdc, 0x7d, 0x93, 0xdb, 0x48}};
static const IID IID_IDWriteTextFormat = {
    0x9c906818, 0x31d7, 0x4fd3, {0xa1, 0x51, 0x7c, 0x5e, 0x22, 0x5d, 0xb5, 0x5a}};

typedef struct IDWriteFactory IDWriteFactory;
typedef struct IDWriteTextFormat IDWriteTextFormat;
typedef struct IDWriteFontCollection IDWriteFontCollection;
#include "dwrite_types.h"

typedef struct IDWriteTextFormatVtbl {
  HRESULT (*QueryInterface)(IDWriteTextFormat *This, REFIID riid, void **object);
  ULONG (*AddRef)(IDWriteTextFormat *This);
  ULONG (*Release)(IDWriteTextFormat *This);
  HRESULT (*SetTextAlignment)(IDWriteTextFormat *This, DWRITE_TEXT_ALIGNMENT alignment);
  HRESULT (*SetParagraphAlignment)(IDWriteTextFormat *This,
                                   DWRITE_PARAGRAPH_ALIGNMENT alignment);
  HRESULT (*SetWordWrapping)(IDWriteTextFormat *This, DWRITE_WORD_WRAPPING wrapping);
  HRESULT (*SetReadingDirection)(IDWriteTextFormat *This,
                                 DWRITE_READING_DIRECTION direction);
  HRESULT (*SetFlowDirection)(IDWriteTextFormat *This, DWRITE_FLOW_DIRECTION direction);
  HRESULT (*SetIncrementalTabStop)(IDWriteTextFormat *This, FLOAT tabStop);
  HRESULT (*SetLineSpacing)(IDWriteTextFormat *This, DWRITE_LINE_SPACING_METHOD method,
                            FLOAT spacing, FLOAT baseline);
  DWRITE_TEXT_ALIGNMENT (*GetTextAlignment)(IDWriteTextFormat *This);
  DWRITE_PARAGRAPH_ALIGNMENT (*GetParagraphAlignment)(IDWriteTextFormat *This);
  DWRITE_WORD_WRAPPING (*GetWordWrapping)(IDWriteTextFormat *This);
  DWRITE_READING_DIRECTION (*GetReadingDirection)(IDWriteTextFormat *This);
  DWRITE_FLOW_DIRECTION (*GetFlowDirection)(IDWriteTextFormat *This);
  FLOAT (*GetIncrementalTabStop)(IDWriteTextFormat *This);
  HRESULT (*GetLineSpacing)(IDWriteTextFormat *This, DWRITE_LINE_SPACING_METHOD *method,
                            FLOAT *spacing, FLOAT *baseline);
  UINT32 (*GetFontFamilyNameLength)(IDWriteTextFormat *This);
  HRESULT (*GetFontFamilyName)(IDWriteTextFormat *This, WCHAR *name, UINT32 size);
  DWRITE_FONT_WEIGHT (*GetFontWeight)(IDWriteTextFormat *This);
  DWRITE_FONT_STYLE (*GetFontStyle)(IDWriteTextFormat *This);
  DWRITE_FONT_STRETCH (*GetFontStretch)(IDWriteTextFormat *This);
  FLOAT (*GetFontSize)(IDWriteTextFormat *This);
  UINT32 (*GetLocaleNameLength)(IDWriteTextFormat *This);
  HRESULT (*GetLocaleName)(IDWriteTextFormat *This, WCHAR *name, UINT32 size);
  HRESULT (*SetTrimming)(IDWriteTextFormat *, const DWRITE_TRIMMING *,
                         IDWriteInlineObject *);
  HRESULT (*GetTrimming)(IDWriteTextFormat *, DWRITE_TRIMMING *,
                         IDWriteInlineObject **);
  HRESULT (*GetFontCollection)(IDWriteTextFormat *, IDWriteFontCollection **);
} IDWriteTextFormatVtbl;

#define IDWriteTextFormat_GetFontCollection(t, o) (t)->lpVtbl->GetFontCollection(t, o)

#define IDWriteTextFormat_SetTrimming(t, v, s) (t)->lpVtbl->SetTrimming(t, v, s)
#define IDWriteTextFormat_GetTrimming(t, v, s) (t)->lpVtbl->GetTrimming(t, v, s)
#define IDWriteTextFormat_AddRef(t) (t)->lpVtbl->AddRef(t)
#define IDWriteTextFormat_QueryInterface(t, i, o) (t)->lpVtbl->QueryInterface(t, i, o)

struct IDWriteTextFormat {
  const IDWriteTextFormatVtbl *lpVtbl;
};

#include "rendering.h"

typedef struct {
  DWORD dwLowDateTime, dwHighDateTime;
} FILETIME;

typedef void *HMONITOR;
static const IID IID_IDWriteNumberSubstitution = {
    0x14885cc9, 0xbab0, 0x4f90, {0xb6, 0xed, 0x5c, 0x36, 0x6a, 0x2c, 0xd0, 0x3d}};
typedef struct IDWriteNumberSubstitution IDWriteNumberSubstitution;

typedef struct IDWriteNumberSubstitutionVtbl {
  HRESULT (*QueryInterface)(IDWriteNumberSubstitution *, REFIID, void **);
  ULONG (*AddRef)(IDWriteNumberSubstitution *);
  ULONG (*Release)(IDWriteNumberSubstitution *);
} IDWriteNumberSubstitutionVtbl;

struct IDWriteNumberSubstitution {
  const IDWriteNumberSubstitutionVtbl *lpVtbl;
};

#define IDWriteNumberSubstitution_QueryInterface(t, i, o)                              \
  (t)->lpVtbl->QueryInterface(t, i, o)
#define IDWriteNumberSubstitution_AddRef(t) (t)->lpVtbl->AddRef(t)
#define IDWriteNumberSubstitution_Release(t) (t)->lpVtbl->Release(t)

typedef struct IDWriteFactoryVtbl {
  HRESULT (*QueryInterface)(IDWriteFactory *This, REFIID riid, void **object);
  ULONG (*AddRef)(IDWriteFactory *This);
  ULONG (*Release)(IDWriteFactory *This);
  HRESULT (*CreateTextFormat)(IDWriteFactory *This, const WCHAR *family,
                              IDWriteFontCollection *collection,
                              DWRITE_FONT_WEIGHT weight, DWRITE_FONT_STYLE style,
                              DWRITE_FONT_STRETCH stretch, FLOAT size,
                              const WCHAR *locale, IDWriteTextFormat **format);
  HRESULT (*CreateCustomRenderingParams)(IDWriteFactory *, FLOAT, FLOAT, FLOAT,
                                         DWRITE_PIXEL_GEOMETRY, DWRITE_RENDERING_MODE,
                                         IDWriteRenderingParams **);
  HRESULT (*CreateTypography)(IDWriteFactory *, IDWriteTypography **);
  HRESULT (*CreateNumberSubstitution)(IDWriteFactory *,
                                      DWRITE_NUMBER_SUBSTITUTION_METHOD, const WCHAR *,
                                      BOOL, IDWriteNumberSubstitution **);
  HRESULT (*CreateRenderingParams)(IDWriteFactory *, IDWriteRenderingParams **);
  HRESULT (*CreateMonitorRenderingParams)(IDWriteFactory *, HMONITOR,
                                          IDWriteRenderingParams **);
  HRESULT (*CreateFontFileReference)(IDWriteFactory *, const WCHAR *, const FILETIME *,
                                     IDWriteFontFile **);
  HRESULT (*CreateFontFace)(IDWriteFactory *, DWRITE_FONT_FACE_TYPE, UINT32,
                            IDWriteFontFile *const *, UINT32, DWRITE_FONT_SIMULATIONS,
                            IDWriteFontFace **);
  HRESULT (*RegisterFontFileLoader)(IDWriteFactory *, IDWriteFontFileLoader *);
  HRESULT (*UnregisterFontFileLoader)(IDWriteFactory *, IDWriteFontFileLoader *);
  HRESULT (*RegisterFontCollectionLoader)(IDWriteFactory *,
                                          IDWriteFontCollectionLoader *);
  HRESULT (*UnregisterFontCollectionLoader)(IDWriteFactory *,
                                            IDWriteFontCollectionLoader *);
  HRESULT (*CreateCustomFontFileReference)(IDWriteFactory *, const void *, UINT32,
                                           IDWriteFontFileLoader *, IDWriteFontFile **);
  HRESULT (*CreateCustomFontCollection)(IDWriteFactory *, IDWriteFontCollectionLoader *,
                                        const void *, UINT32, IDWriteFontCollection **);
  HRESULT (*CreateTextLayout)(IDWriteFactory *, const WCHAR *, UINT32,
                              IDWriteTextFormat *, FLOAT, FLOAT, IDWriteTextLayout **);
  HRESULT (*CreateGdiCompatibleTextLayout)(IDWriteFactory *, const WCHAR *, UINT32,
                                           IDWriteTextFormat *, FLOAT, FLOAT, FLOAT,
                                           const DWRITE_MATRIX *, BOOL,
                                           IDWriteTextLayout **);
  HRESULT (*CreateEllipsisTrimmingSign)(IDWriteFactory *, IDWriteTextFormat *,
                                        IDWriteInlineObject **);
  HRESULT (*CreateTextAnalyzer)(IDWriteFactory *, IDWriteTextAnalyzer **);
  HRESULT (*CreateGlyphRunAnalysis)(IDWriteFactory *, const DWRITE_GLYPH_RUN *, FLOAT,
                                    const DWRITE_MATRIX *, DWRITE_RENDERING_MODE,
                                    DWRITE_MEASURING_MODE, FLOAT, FLOAT,
                                    IDWriteGlyphRunAnalysis **);
  HRESULT (*GetGdiInterop)(IDWriteFactory *, IDWriteGdiInterop **);
  HRESULT (*GetSystemFontCollection)(IDWriteFactory *, IDWriteFontCollection **, BOOL);
} IDWriteFactoryVtbl;

#define IDWriteFactory_GetSystemFontCollection(self, a, b)                             \
  (self)->lpVtbl->GetSystemFontCollection(self, a, b)

#define IDWriteFactory_GetGdiInterop(self, a) (self)->lpVtbl->GetGdiInterop(self, a)

#define IDWriteFactory_CreateGlyphRunAnalysis(self, a, b, c, d, e, f, g, h)            \
  (self)->lpVtbl->CreateGlyphRunAnalysis(self, a, b, c, d, e, f, g, h)

#define IDWriteFactory_CreateTextAnalyzer(self, a)                                     \
  (self)->lpVtbl->CreateTextAnalyzer(self, a)

#define IDWriteFactory_CreateEllipsisTrimmingSign(self, a, b)                          \
  (self)->lpVtbl->CreateEllipsisTrimmingSign(self, a, b)

#define IDWriteFactory_CreateTextLayout(self, a, b, c, d, e, f)                        \
  (self)->lpVtbl->CreateTextLayout(self, a, b, c, d, e, f)
#define IDWriteFactory_CreateGdiCompatibleTextLayout(self, a, b, c, d, e, f, g, h, i)  \
  (self)->lpVtbl->CreateGdiCompatibleTextLayout(self, a, b, c, d, e, f, g, h, i)

#define IDWriteFactory_RegisterFontFileLoader(self, a)                                 \
  (self)->lpVtbl->RegisterFontFileLoader(self, a)
#define IDWriteFactory_UnregisterFontFileLoader(self, a)                               \
  (self)->lpVtbl->UnregisterFontFileLoader(self, a)
#define IDWriteFactory_RegisterFontCollectionLoader(self, a)                           \
  (self)->lpVtbl->RegisterFontCollectionLoader(self, a)
#define IDWriteFactory_UnregisterFontCollectionLoader(self, a)                         \
  (self)->lpVtbl->UnregisterFontCollectionLoader(self, a)
#define IDWriteFactory_CreateCustomFontFileReference(self, a, b, c, d)                 \
  (self)->lpVtbl->CreateCustomFontFileReference(self, a, b, c, d)
#define IDWriteFactory_CreateCustomFontCollection(self, a, b, c, d)                    \
  (self)->lpVtbl->CreateCustomFontCollection(self, a, b, c, d)

#define IDWriteFactory_CreateFontFileReference(self, a, b, c)                          \
  (self)->lpVtbl->CreateFontFileReference(self, a, b, c)
#define IDWriteFactory_CreateFontFace(self, a, b, c, d, e, f)                          \
  (self)->lpVtbl->CreateFontFace(self, a, b, c, d, e, f)

#define IDWriteFactory_CreateTypography(t, o) (t)->lpVtbl->CreateTypography(t, o)
#define IDWriteFactory_CreateNumberSubstitution(t, m, l, b, o)                         \
  (t)->lpVtbl->CreateNumberSubstitution(t, m, l, b, o)
#define IDWriteFactory_CreateRenderingParams(t, o)                                     \
  (t)->lpVtbl->CreateRenderingParams(t, o)
#define IDWriteFactory_CreateMonitorRenderingParams(t, m, o)                           \
  (t)->lpVtbl->CreateMonitorRenderingParams(t, m, o)

#define IDWriteFactory_CreateCustomRenderingParams(t, a, b, c, d, e, f)                \
  (t)->lpVtbl->CreateCustomRenderingParams(t, a, b, c, d, e, f)

struct IDWriteFactory {
  const IDWriteFactoryVtbl *lpVtbl;
};

#define IDWriteFactory_Release(this) (this)->lpVtbl->Release(this)
#define IDWriteFactory_CreateTextFormat(this, A, B, C, D, E, F, G, H)                  \
  (this)->lpVtbl->CreateTextFormat(this, A, B, C, D, E, F, G, H)
#define IDWriteTextFormat_Release(this) (this)->lpVtbl->Release(this)
#define IDWriteTextFormat_SetTextAlignment(this, A)                                    \
  (this)->lpVtbl->SetTextAlignment(this, A)
#define IDWriteTextFormat_SetParagraphAlignment(this, A)                               \
  (this)->lpVtbl->SetParagraphAlignment(this, A)
#define IDWriteTextFormat_SetWordWrapping(this, A)                                     \
  (this)->lpVtbl->SetWordWrapping(this, A)
#define IDWriteTextFormat_SetReadingDirection(this, A)                                 \
  (this)->lpVtbl->SetReadingDirection(this, A)
#define IDWriteTextFormat_SetFlowDirection(this, A)                                    \
  (this)->lpVtbl->SetFlowDirection(this, A)
#define IDWriteTextFormat_SetIncrementalTabStop(this, A)                               \
  (this)->lpVtbl->SetIncrementalTabStop(this, A)
#define IDWriteTextFormat_SetLineSpacing(this, A, B, C)                                \
  (this)->lpVtbl->SetLineSpacing(this, A, B, C)
#define IDWriteTextFormat_GetTextAlignment(this) (this)->lpVtbl->GetTextAlignment(this)
#define IDWriteTextFormat_GetParagraphAlignment(this)                                  \
  (this)->lpVtbl->GetParagraphAlignment(this)
#define IDWriteTextFormat_GetWordWrapping(this) (this)->lpVtbl->GetWordWrapping(this)
#define IDWriteTextFormat_GetReadingDirection(this)                                    \
  (this)->lpVtbl->GetReadingDirection(this)
#define IDWriteTextFormat_GetFlowDirection(this) (this)->lpVtbl->GetFlowDirection(this)
#define IDWriteTextFormat_GetIncrementalTabStop(this)                                  \
  (this)->lpVtbl->GetIncrementalTabStop(this)
#define IDWriteTextFormat_GetLineSpacing(this, A, B, C)                                \
  (this)->lpVtbl->GetLineSpacing(this, A, B, C)
#define IDWriteTextFormat_GetFontFamilyNameLength(this)                                \
  (this)->lpVtbl->GetFontFamilyNameLength(this)
#define IDWriteTextFormat_GetFontFamilyName(this, A, B)                                \
  (this)->lpVtbl->GetFontFamilyName(this, A, B)
#define IDWriteTextFormat_GetFontWeight(this) (this)->lpVtbl->GetFontWeight(this)
#define IDWriteTextFormat_GetFontStyle(this) (this)->lpVtbl->GetFontStyle(this)
#define IDWriteTextFormat_GetFontStretch(this) (this)->lpVtbl->GetFontStretch(this)
#define IDWriteTextFormat_GetFontSize(this) (this)->lpVtbl->GetFontSize(this)
#define IDWriteTextFormat_GetLocaleNameLength(this)                                    \
  (this)->lpVtbl->GetLocaleNameLength(this)
#define IDWriteTextFormat_GetLocaleName(this, A, B)                                    \
  (this)->lpVtbl->GetLocaleName(this, A, B)

typedef struct {
  D2dObject base;
  WCHAR *family, *locale;
  DWRITE_FONT_WEIGHT weight;
  DWRITE_FONT_STYLE style;
  DWRITE_FONT_STRETCH stretch;
  FLOAT size, tab;
  DWRITE_TEXT_ALIGNMENT alignment;
  DWRITE_PARAGRAPH_ALIGNMENT paragraph;
  DWRITE_WORD_WRAPPING wrapping;
  DWRITE_READING_DIRECTION reading;
  DWRITE_FLOW_DIRECTION flow;
  DWRITE_LINE_SPACING_METHOD spacing_method;
  FLOAT spacing, baseline;
  DWRITE_TRIMMING trimming;
  IDWriteInlineObject *sign;
  IDWriteFontCollection *collection;
} DwTextFormat;

D2D_API DwTextFormat *dw_format(IDWriteTextFormat *f) {
  return (DwTextFormat *)f;
}

D2D_API void dw_format_destroy(void *self) {
  IDWriteInlineObject *sign = ((DwTextFormat *)self)->sign;
  if (sign) {
    IUnknown_Release((IUnknown *)sign);
  }
  IDWriteFontCollection *c = ((DwTextFormat *)self)->collection;
  if (c) {
    IUnknown_Release((IUnknown *)c);
  }
  free(((DwTextFormat *)self)->family);
  free(((DwTextFormat *)self)->locale);
}

D2D_API HRESULT dw_format_query(IDWriteTextFormat *f, REFIID riid, void **o) {
  return d2d_query(f, riid, o);
}

D2D_API ULONG dw_format_add_ref(IDWriteTextFormat *f) {
  return d2d_add_ref(f);
}

D2D_API ULONG dw_format_release(IDWriteTextFormat *f) {
  return d2d_release(f);
}

D2D_API HRESULT dw_set_alignment(IDWriteTextFormat *f, DWRITE_TEXT_ALIGNMENT v) {
  if ((unsigned)v > DWRITE_TEXT_ALIGNMENT_JUSTIFIED) {
    return E_INVALIDARG;
  }
  dw_format(f)->alignment = v;
  return S_OK;
}

D2D_API HRESULT dw_set_paragraph(IDWriteTextFormat *f, DWRITE_PARAGRAPH_ALIGNMENT v) {
  if ((unsigned)v > DWRITE_PARAGRAPH_ALIGNMENT_CENTER) {
    return E_INVALIDARG;
  }
  dw_format(f)->paragraph = v;
  return S_OK;
}

D2D_API HRESULT dw_set_wrapping(IDWriteTextFormat *f, DWRITE_WORD_WRAPPING v) {
  if ((unsigned)v > DWRITE_WORD_WRAPPING_NO_WRAP) {
    return E_INVALIDARG;
  }
  dw_format(f)->wrapping = v;
  return S_OK;
}

D2D_API HRESULT dw_set_reading(IDWriteTextFormat *f, DWRITE_READING_DIRECTION v) {
  if ((unsigned)v > DWRITE_READING_DIRECTION_RIGHT_TO_LEFT) {
    return E_INVALIDARG;
  }
  dw_format(f)->reading = v;
  return S_OK;
}

D2D_API HRESULT dw_set_flow(IDWriteTextFormat *f, DWRITE_FLOW_DIRECTION v) {
  if ((unsigned)v != DWRITE_FLOW_DIRECTION_TOP_TO_BOTTOM) {
    return E_INVALIDARG;
  }
  dw_format(f)->flow = v;
  return S_OK;
}

D2D_API HRESULT dw_set_tab(IDWriteTextFormat *f, FLOAT v) {
  if (!(v > 0)) {
    return E_INVALIDARG;
  }
  dw_format(f)->tab = v;
  return S_OK;
}

D2D_API HRESULT dw_set_spacing(IDWriteTextFormat *f, DWRITE_LINE_SPACING_METHOD method,
                               FLOAT spacing, FLOAT baseline) {
  if ((unsigned)method > DWRITE_LINE_SPACING_METHOD_UNIFORM || spacing < 0 ||
      baseline < 0) {
    return E_INVALIDARG;
  }
  dw_format(f)->spacing_method = method;
  dw_format(f)->spacing = spacing;
  dw_format(f)->baseline = baseline;
  return S_OK;
}

D2D_API DWRITE_TEXT_ALIGNMENT dw_get_alignment(IDWriteTextFormat *f) {
  return dw_format(f)->alignment;
}

D2D_API DWRITE_PARAGRAPH_ALIGNMENT dw_get_paragraph(IDWriteTextFormat *f) {
  return dw_format(f)->paragraph;
}

D2D_API DWRITE_WORD_WRAPPING dw_get_wrapping(IDWriteTextFormat *f) {
  return dw_format(f)->wrapping;
}

D2D_API DWRITE_READING_DIRECTION dw_get_reading(IDWriteTextFormat *f) {
  return dw_format(f)->reading;
}

D2D_API DWRITE_FLOW_DIRECTION dw_get_flow(IDWriteTextFormat *f) {
  return dw_format(f)->flow;
}

D2D_API FLOAT dw_get_tab(IDWriteTextFormat *f) {
  return dw_format(f)->tab;
}

D2D_API HRESULT dw_get_spacing(IDWriteTextFormat *f, DWRITE_LINE_SPACING_METHOD *method,
                               FLOAT *spacing, FLOAT *baseline) {
  *method = dw_format(f)->spacing_method;
  *spacing = dw_format(f)->spacing;
  *baseline = dw_format(f)->baseline;
  return S_OK;
}

D2D_API HRESULT dw_copy_name(const WCHAR *name, WCHAR *out, UINT32 size) {
  size_t n = d2d_wide_length(name);
  if (!out || size <= n) {
    return (HRESULT)0x8007007A; /* E_NOT_SUFFICIENT_BUFFER */
  }
  memcpy(out, name, (n + 1) * sizeof *name);
  return S_OK;
}

D2D_API UINT32 dw_family_length(IDWriteTextFormat *f) {
  return (UINT32)d2d_wide_length(dw_format(f)->family);
}

D2D_API HRESULT dw_family(IDWriteTextFormat *f, WCHAR *out, UINT32 size) {
  return dw_copy_name(dw_format(f)->family, out, size);
}

D2D_API DWRITE_FONT_WEIGHT dw_weight(IDWriteTextFormat *f) {
  return dw_format(f)->weight;
}

D2D_API DWRITE_FONT_STYLE dw_style(IDWriteTextFormat *f) {
  return dw_format(f)->style;
}

D2D_API DWRITE_FONT_STRETCH dw_stretch(IDWriteTextFormat *f) {
  return dw_format(f)->stretch;
}

D2D_API FLOAT dw_size(IDWriteTextFormat *f) {
  return dw_format(f)->size;
}

D2D_API UINT32 dw_locale_length(IDWriteTextFormat *f) {
  return (UINT32)d2d_wide_length(dw_format(f)->locale);
}

D2D_API HRESULT dw_locale(IDWriteTextFormat *f, WCHAR *out, UINT32 size) {
  return dw_copy_name(dw_format(f)->locale, out, size);
}

D2D_API HRESULT dw_set_trimming(IDWriteTextFormat *self, const DWRITE_TRIMMING *trim,
                                IDWriteInlineObject *sign) {
  if (!trim || (unsigned)trim->granularity > DWRITE_TRIMMING_GRANULARITY_WORD) {
    return E_INVALIDARG;
  }
  DwTextFormat *f = dw_format(self);
  if (sign) {
    IUnknown_AddRef((IUnknown *)sign);
  }
  if (f->sign) {
    IUnknown_Release((IUnknown *)f->sign);
  }
  f->trimming = *trim;
  f->sign = sign;
  return S_OK;
}

D2D_API HRESULT dw_get_trimming(IDWriteTextFormat *self, DWRITE_TRIMMING *trim,
                                IDWriteInlineObject **sign) {
  if (!trim || !sign) {
    return E_INVALIDARG;
  }
  DwTextFormat *f = dw_format(self);
  *trim = f->trimming;
  *sign = f->sign;
  if (*sign) {
    IUnknown_AddRef((IUnknown *)*sign);
  }
  return S_OK;
}

D2D_API HRESULT dw_format_collection(IDWriteTextFormat *self,
                                     IDWriteFontCollection **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = dw_format(self)->collection;
  if (!*out) {
    return E_NOTIMPL;
  }
  IUnknown_AddRef((IUnknown *)*out);
  return S_OK;
}

static const IDWriteTextFormatVtbl dw_format_methods = {
    dw_format_query,  dw_format_add_ref, dw_format_release, dw_set_alignment,
    dw_set_paragraph, dw_set_wrapping,   dw_set_reading,    dw_set_flow,
    dw_set_tab,       dw_set_spacing,    dw_get_alignment,  dw_get_paragraph,
    dw_get_wrapping,  dw_get_reading,    dw_get_flow,       dw_get_tab,
    dw_get_spacing,   dw_family_length,  dw_family,         dw_weight,
    dw_style,         dw_stretch,        dw_size,           dw_locale_length,
    dw_locale,        dw_set_trimming,   dw_get_trimming,   dw_format_collection};
static const IID *const dw_format_iids[] = {&IID_IDWriteTextFormat, NULL};

D2D_API WCHAR *dw_wide_copy(const WCHAR *s) {
  size_t n = d2d_wide_length(s);
  WCHAR *copy = (WCHAR *)malloc((n + 1) * sizeof *copy);
  if (copy) {
    memcpy(copy, s, n * sizeof *copy);
    copy[n] = 0;
  }
  return copy;
}

D2D_API HRESULT dw_factory_query(IDWriteFactory *f, REFIID riid, void **o) {
  return d2d_query(f, riid, o);
}

D2D_API ULONG dw_factory_add_ref(IDWriteFactory *f) {
  return d2d_add_ref(f);
}

D2D_API ULONG dw_factory_release(IDWriteFactory *f) {
  return d2d_release(f);
}

D2D_API HRESULT dw_create_format(IDWriteFactory *self, const WCHAR *family,
                                 IDWriteFontCollection *collection,
                                 DWRITE_FONT_WEIGHT weight, DWRITE_FONT_STYLE style,
                                 DWRITE_FONT_STRETCH stretch, FLOAT size,
                                 const WCHAR *locale, IDWriteTextFormat **out) {
  (void)self;

  if (!out) {
    return E_INVALIDARG;
  }
  *out = NULL;
  if (!family || !locale || !(size > 0) || weight < 1 || weight > 999 ||
      (unsigned)style > DWRITE_FONT_STYLE_ITALIC || stretch < 1 || stretch > 9) {
    return E_INVALIDARG;
  }
  DwTextFormat *f =
      (DwTextFormat *)d2d_object(sizeof *f, &dw_format_methods, dw_format_iids);
  if (!f) {
    return E_OUTOFMEMORY;
  }
  f->base.destroy = dw_format_destroy;
  f->family = dw_wide_copy(family);
  f->locale = dw_wide_copy(locale);
  if (!f->family || !f->locale) {
    d2d_release(f);
    return E_OUTOFMEMORY;
  }
  f->collection = collection;
  if (collection) {
    IUnknown_AddRef((IUnknown *)collection);
  }
  f->weight = weight;
  f->style = style;
  f->stretch = stretch;
  f->size = size;
  f->tab = size * 4;
  *out = (IDWriteTextFormat *)f;
  return S_OK;
}

#include "typography.h"
#include "fonts.h"
#include "collections.h"
#include "layout.h"
#include "text_renderer.h"
#include "analysis.h"
#include "glyphs.h"
#include "gdi.h"
static const IDWriteFactoryVtbl dw_factory_methods = {dw_factory_query,
                                                      dw_factory_add_ref,
                                                      dw_factory_release,
                                                      dw_create_format,
                                                      dw_create_params,
                                                      dw_create_typography,
                                                      dw_create_numbers,
                                                      dw_default_params,
                                                      dw_monitor_params,
                                                      dw_local_file,
                                                      dw_create_face,
                                                      dw_register_file,
                                                      dw_unregister_file,
                                                      dw_register_collection,
                                                      dw_unregister_collection,
                                                      dw_custom_file,
                                                      dw_custom_collection,
                                                      dw_create_layout,
                                                      dw_create_gdi_layout,
                                                      dw_create_ellipsis,
                                                      dw_create_analyzer,
                                                      dw_create_alpha,
                                                      dw_get_gdi,
                                                      dw_system_collection};
static const IID *const dw_factory_iids[] = {&IID_IDWriteFactory, NULL};

D2D_API HRESULT DWriteCreateFactory(DWRITE_FACTORY_TYPE type, REFIID riid,
                                    IUnknown **factory) {
  if (!factory) {
    return E_INVALIDARG;
  }
  *factory = NULL;
  if ((unsigned)type > DWRITE_FACTORY_TYPE_ISOLATED) {
    return E_INVALIDARG;
  }
  DwFactory *f =
      (DwFactory *)d2d_object(sizeof(DwFactory), &dw_factory_methods, dw_factory_iids);
  if (!f) {
    return E_OUTOFMEMORY;
  }
  f->base.destroy = dw_factory_destroy;
  HRESULT hr = d2d_query(f, riid, (void **)factory);
  d2d_release(f);
  return hr;
}

#endif
