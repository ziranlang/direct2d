/* DirectWrite UTF-16 source/sink analysis and simple glyph placement. */
#ifndef ZIRAN_DWRITE_ANALYSIS_H
#define ZIRAN_DWRITE_ANALYSIS_H

typedef struct IDWriteTextAnalysisSourceVtbl {
  DW_UNKNOWN(IDWriteTextAnalysisSource)
  HRESULT (*GetTextAtPosition)(IDWriteTextAnalysisSource *, UINT32, const WCHAR **,
                               UINT32 *);
  HRESULT (*GetTextBeforePosition)(IDWriteTextAnalysisSource *, UINT32, const WCHAR **,
                                   UINT32 *);
  DWRITE_READING_DIRECTION (*GetParagraphReadingDirection)(IDWriteTextAnalysisSource *);
  HRESULT (*GetLocaleName)(IDWriteTextAnalysisSource *, UINT32, UINT32 *,
                           const WCHAR **);
  HRESULT (*GetNumberSubstitution)(IDWriteTextAnalysisSource *, UINT32, UINT32 *,
                                   IDWriteNumberSubstitution **);
} IDWriteTextAnalysisSourceVtbl;

#define IDWriteTextAnalysisSource_QueryInterface(self, a, b)                           \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteTextAnalysisSource_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteTextAnalysisSource_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteTextAnalysisSource_GetTextAtPosition(self, a, b, c)                     \
  (self)->lpVtbl->GetTextAtPosition(self, a, b, c)
#define IDWriteTextAnalysisSource_GetTextBeforePosition(self, a, b, c)                 \
  (self)->lpVtbl->GetTextBeforePosition(self, a, b, c)
#define IDWriteTextAnalysisSource_GetParagraphReadingDirection(self)                   \
  (self)->lpVtbl->GetParagraphReadingDirection(self)
#define IDWriteTextAnalysisSource_GetLocaleName(self, a, b, c)                         \
  (self)->lpVtbl->GetLocaleName(self, a, b, c)
#define IDWriteTextAnalysisSource_GetNumberSubstitution(self, a, b, c)                 \
  (self)->lpVtbl->GetNumberSubstitution(self, a, b, c)

typedef struct IDWriteTextAnalysisSinkVtbl {
  DW_UNKNOWN(IDWriteTextAnalysisSink)
  HRESULT (*SetScriptAnalysis)(IDWriteTextAnalysisSink *, UINT32, UINT32,
                               const DWRITE_SCRIPT_ANALYSIS *);
  HRESULT (*SetLineBreakpoints)(IDWriteTextAnalysisSink *, UINT32, UINT32,
                                const DWRITE_LINE_BREAKPOINT *);
  HRESULT (*SetBidiLevel)(IDWriteTextAnalysisSink *, UINT32, UINT32, UINT8, UINT8);
  HRESULT (*SetNumberSubstitution)(IDWriteTextAnalysisSink *, UINT32, UINT32,
                                   IDWriteNumberSubstitution *);
} IDWriteTextAnalysisSinkVtbl;

#define IDWriteTextAnalysisSink_QueryInterface(self, a, b)                             \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteTextAnalysisSink_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteTextAnalysisSink_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteTextAnalysisSink_SetScriptAnalysis(self, a, b, c)                       \
  (self)->lpVtbl->SetScriptAnalysis(self, a, b, c)
#define IDWriteTextAnalysisSink_SetLineBreakpoints(self, a, b, c)                      \
  (self)->lpVtbl->SetLineBreakpoints(self, a, b, c)
#define IDWriteTextAnalysisSink_SetBidiLevel(self, a, b, c, d)                         \
  (self)->lpVtbl->SetBidiLevel(self, a, b, c, d)
#define IDWriteTextAnalysisSink_SetNumberSubstitution(self, a, b, c)                   \
  (self)->lpVtbl->SetNumberSubstitution(self, a, b, c)

typedef struct IDWriteTextAnalyzerVtbl {
  DW_UNKNOWN(IDWriteTextAnalyzer)
  HRESULT (*AnalyzeScript)(IDWriteTextAnalyzer *, IDWriteTextAnalysisSource *, UINT32,
                           UINT32, IDWriteTextAnalysisSink *);
  HRESULT (*AnalyzeBidi)(IDWriteTextAnalyzer *, IDWriteTextAnalysisSource *, UINT32,
                         UINT32, IDWriteTextAnalysisSink *);
  HRESULT (*AnalyzeNumberSubstitution)(IDWriteTextAnalyzer *,
                                       IDWriteTextAnalysisSource *, UINT32, UINT32,
                                       IDWriteTextAnalysisSink *);
  HRESULT (*AnalyzeLineBreakpoints)(IDWriteTextAnalyzer *, IDWriteTextAnalysisSource *,
                                    UINT32, UINT32, IDWriteTextAnalysisSink *);
  HRESULT (*GetGlyphs)(IDWriteTextAnalyzer *, const WCHAR *, UINT32, IDWriteFontFace *,
                       BOOL, BOOL, const DWRITE_SCRIPT_ANALYSIS *, const WCHAR *,
                       IDWriteNumberSubstitution *,
                       const DWRITE_TYPOGRAPHIC_FEATURES **, const UINT32 *, UINT32,
                       UINT32, UINT16 *, DWRITE_SHAPING_TEXT_PROPERTIES *, UINT16 *,
                       DWRITE_SHAPING_GLYPH_PROPERTIES *, UINT32 *);
  HRESULT (*GetGlyphPlacements)(IDWriteTextAnalyzer *, const WCHAR *, const UINT16 *,
                                DWRITE_SHAPING_TEXT_PROPERTIES *, UINT32,
                                const UINT16 *, const DWRITE_SHAPING_GLYPH_PROPERTIES *,
                                UINT32, IDWriteFontFace *, FLOAT, BOOL, BOOL,
                                const DWRITE_SCRIPT_ANALYSIS *, const WCHAR *,
                                const DWRITE_TYPOGRAPHIC_FEATURES **, const UINT32 *,
                                UINT32, FLOAT *, DWRITE_GLYPH_OFFSET *);
  HRESULT (*GetGdiCompatibleGlyphPlacements)(
      IDWriteTextAnalyzer *, const WCHAR *, const UINT16 *,
      DWRITE_SHAPING_TEXT_PROPERTIES *, UINT32, const UINT16 *,
      const DWRITE_SHAPING_GLYPH_PROPERTIES *, UINT32, IDWriteFontFace *, FLOAT, FLOAT,
      const DWRITE_MATRIX *, BOOL, BOOL, BOOL, const DWRITE_SCRIPT_ANALYSIS *,
      const WCHAR *, const DWRITE_TYPOGRAPHIC_FEATURES **, const UINT32 *, UINT32,
      FLOAT *, DWRITE_GLYPH_OFFSET *);
} IDWriteTextAnalyzerVtbl;

#define IDWriteTextAnalyzer_QueryInterface(self, a, b)                                 \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteTextAnalyzer_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteTextAnalyzer_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteTextAnalyzer_AnalyzeScript(self, a, b, c, d)                            \
  (self)->lpVtbl->AnalyzeScript(self, a, b, c, d)
#define IDWriteTextAnalyzer_AnalyzeBidi(self, a, b, c, d)                              \
  (self)->lpVtbl->AnalyzeBidi(self, a, b, c, d)
#define IDWriteTextAnalyzer_AnalyzeNumberSubstitution(self, a, b, c, d)                \
  (self)->lpVtbl->AnalyzeNumberSubstitution(self, a, b, c, d)
#define IDWriteTextAnalyzer_AnalyzeLineBreakpoints(self, a, b, c, d)                   \
  (self)->lpVtbl->AnalyzeLineBreakpoints(self, a, b, c, d)
#define IDWriteTextAnalyzer_GetGlyphs(self, a, b, c, d, e, f, g, h, i, j, k, l, m, n,  \
                                      o, p, q)                                         \
  (self)->lpVtbl->GetGlyphs(self, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q)
#define IDWriteTextAnalyzer_GetGlyphPlacements(self, a, b, c, d, e, f, g, h, i, j, k,  \
                                               l, m, n, o, p, q, r)                    \
  (self)->lpVtbl->GetGlyphPlacements(self, a, b, c, d, e, f, g, h, i, j, k, l, m, n,   \
                                     o, p, q, r)
#define IDWriteTextAnalyzer_GetGdiCompatibleGlyphPlacements(                           \
    self, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u)               \
  (self)->lpVtbl->GetGdiCompatibleGlyphPlacements(self, a, b, c, d, e, f, g, h, i, j,  \
                                                  k, l, m, n, o, p, q, r, s, t, u)

/* Source fragments can end in the middle of a run. Keep offsets in UTF-16 units. */
D2D_API HRESULT da_read(IDWriteTextAnalysisSource *source, UINT32 pos, UINT32 n,
                        WCHAR **out) {
  *out = NULL;
  if (!source || n > 0x7fffffffu || pos > 0xffffffffu - n) {
    return E_INVALIDARG;
  }
  WCHAR *buf = (WCHAR *)malloc(sizeof(WCHAR) * n);
  if (!buf && n) {
    return E_OUTOFMEMORY;
  }
  for (UINT32 i = 0; i < n;) {
    const WCHAR *part = NULL;
    UINT32 len = 0;
    HRESULT hr =
        IDWriteTextAnalysisSource_GetTextAtPosition(source, pos + i, &part, &len);
    if (FAILED(hr) || !part || !len) {
      free(buf);
      return FAILED(hr) ? hr : E_INVALIDARG;
    }
    if (len > n - i) {
      len = n - i;
    }
    memcpy(buf + i, part, len * sizeof(WCHAR));
    i += len;
  }
  *out = buf;
  return S_OK;
}

/* Script numbers are local opaque identifiers. Common punctuation inherits the
 * preceding script, or the first strong script at the start of a paragraph. */
D2D_API UINT16 da_script(WCHAR c) {
  if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= 0xc0 && c <= 0x2af)) {
    return 1;
  }
  if (c >= 0x590 && c <= 0x5ff) {
    return 2;
  }
  if ((c >= 0x600 && c <= 0x6ff) || (c >= 0x750 && c <= 0x77f)) {
    return 3;
  }
  if (c >= 0x370 && c <= 0x3ff) {
    return 4;
  }
  if (c >= 0x400 && c <= 0x52f) {
    return 5;
  }
  if (c >= 0x4e00 && c <= 0x9fff) {
    return 6;
  }
  if (c >= 0x3040 && c <= 0x309f) {
    return 7;
  }
  if (c >= 0x30a0 && c <= 0x30ff) {
    return 8;
  }
  if (c >= 0xac00 && c <= 0xd7af) {
    return 9;
  }
  if (c >= 0x900 && c < 0xe00) {
    return (UINT16)(10 + (c - 0x900) / 128);
  }
  return 0;
}

D2D_API int da_dir(WCHAR c) {
  UINT16 script = da_script(c);
  if (script == 2 || script == 3) {
    return 1;
  }
  if (script || (c >= '0' && c <= '9')) {
    return 0;
  }
  return -1;
}

D2D_API HRESULT da_AnalyzeScript(IDWriteTextAnalyzer *This,
                                 IDWriteTextAnalysisSource *source, UINT32 position,
                                 UINT32 length, IDWriteTextAnalysisSink *sink) {
  (void)This;
  if (!sink) {
    return E_INVALIDARG;
  }
  WCHAR *s = NULL;
  HRESULT hr = da_read(source, position, length, &s);
  if (FAILED(hr)) {
    return hr;
  }
  DWRITE_SCRIPT_ANALYSIS run = {0};
  for (UINT32 i = 0; i < length && !run.script; ++i) {
    run.script = da_script(s[i]);
  }
  UINT32 start = 0;
  for (UINT32 i = 0; i < length; ++i) {
    UINT16 script = da_script(s[i]);
    DWRITE_SCRIPT_SHAPES shape =
        s[i] < 32 ? DWRITE_SCRIPT_SHAPES_NO_VISUAL : DWRITE_SCRIPT_SHAPES_DEFAULT;
    if (i && ((script && script != run.script) || shape != run.shapes)) {
      hr = IDWriteTextAnalysisSink_SetScriptAnalysis(sink, position + start, i - start,
                                                     &run);
      if (FAILED(hr)) {
        break;
      }
      start = i;
    }
    if (script) {
      run.script = script;
    }
    run.shapes = shape;
  }
  if (SUCCEEDED(hr) && length) {
    hr = IDWriteTextAnalysisSink_SetScriptAnalysis(sink, position + start,
                                                   length - start, &run);
  }
  free(s);
  return hr;
}

/* Resolve strong and neutral spans in plain paragraphs without explicit bidi controls.
 */
D2D_API HRESULT da_AnalyzeBidi(IDWriteTextAnalyzer *This,
                               IDWriteTextAnalysisSource *source, UINT32 position,
                               UINT32 length, IDWriteTextAnalysisSink *sink) {
  (void)This;
  if (!sink) {
    return E_INVALIDARG;
  }
  WCHAR *s = NULL;
  HRESULT hr = da_read(source, position, length, &s);
  if (FAILED(hr)) {
    return hr;
  }
  int base = IDWriteTextAnalysisSource_GetParagraphReadingDirection(source) ==
             DWRITE_READING_DIRECTION_RIGHT_TO_LEFT;
  int last = base, level = base;
  UINT32 start = 0;
  for (UINT32 i = 0; i < length;) {
    UINT32 end = i + 1;
    int dir = da_dir(s[i]);
    if (dir < 0) {
      while (end < length && da_dir(s[end]) < 0) {
        ++end;
      }
      int next = end < length ? da_dir(s[end]) : base;
      dir = last == next ? last : base;
    } else {
      last = dir;
    }
    int current = dir ? 1 : base * 2;
    if (i && level != current) {
      hr = IDWriteTextAnalysisSink_SetBidiLevel(sink, position + start, i - start, base,
                                                level);
      if (FAILED(hr)) {
        break;
      }
      start = i;
    }
    level = current;
    i = end;
  }
  if (SUCCEEDED(hr) && length) {
    hr = IDWriteTextAnalysisSink_SetBidiLevel(sink, position + start, length - start,
                                              base, level);
  }
  free(s);
  return hr;
}

D2D_API HRESULT da_AnalyzeLineBreakpoints(IDWriteTextAnalyzer *This,
                                          IDWriteTextAnalysisSource *source,
                                          UINT32 position, UINT32 length,
                                          IDWriteTextAnalysisSink *sink) {
  (void)This;
  if (!sink) {
    return E_INVALIDARG;
  }
  WCHAR *s = NULL;
  HRESULT hr = da_read(source, position, length, &s);
  if (FAILED(hr)) {
    return hr;
  }
  DWRITE_LINE_BREAKPOINT *bp = (DWRITE_LINE_BREAKPOINT *)calloc(length, sizeof *bp);
  if (!bp && length) {
    free(s);
    return E_OUTOFMEMORY;
  }
  for (UINT32 i = 0; i < length; ++i) {
    WCHAR c = s[i];
    int hard = c == '\r' || c == '\n' || c == 0x2028 || c == 0x2029;
    int space = c == ' ' || c == '\t' || c == 0x3000 || (c >= 0x2000 && c <= 0x200a);
    int after = DWRITE_BREAK_CONDITION_MAY_NOT_BREAK;
    if (hard) {
      if (c != '\r' || i + 1 == length || s[i + 1] != '\n') {
        after = DWRITE_BREAK_CONDITION_MUST_BREAK;
      }
    } else if (i + 1 == length || space || c == '-' || c == 0xad || c == 0x200b ||
               da_script(c) == 6) {
      after = DWRITE_BREAK_CONDITION_CAN_BREAK;
    }
    if (!hard && i + 1 < length &&
        (s[i + 1] == ' ' || s[i + 1] == '\n' || s[i + 1] == '\r' || s[i + 1] == 0xa0)) {
      after = DWRITE_BREAK_CONDITION_MAY_NOT_BREAK;
    }
    bp[i].breakConditionBefore =
        i ? bp[i - 1].breakConditionAfter : DWRITE_BREAK_CONDITION_MAY_NOT_BREAK;
    bp[i].breakConditionAfter = after;
    bp[i].isWhitespace = space || hard || c == 0xa0;
    bp[i].isSoftHyphen = c == 0xad;
  }
  if (length) {
    hr = IDWriteTextAnalysisSink_SetLineBreakpoints(sink, position, length, bp);
  }
  free(bp);
  free(s);
  return hr;
}

D2D_API HRESULT da_AnalyzeNumberSubstitution(IDWriteTextAnalyzer *This,
                                             IDWriteTextAnalysisSource *source,
                                             UINT32 position, UINT32 length,
                                             IDWriteTextAnalysisSink *sink) {
  (void)This;
  if (!source || !sink || position > 0xffffffffu - length) {
    return E_INVALIDARG;
  }
  while (length) {
    UINT32 n = 0;
    IDWriteNumberSubstitution *sub = NULL;
    HRESULT hr =
        IDWriteTextAnalysisSource_GetNumberSubstitution(source, position, &n, &sub);
    if (FAILED(hr)) {
      return hr;
    }
    if (n > length) {
      n = length;
    }
    if (sub) {
      if (n) {
        hr = IDWriteTextAnalysisSink_SetNumberSubstitution(sink, position, n, sub);
      }
      IDWriteNumberSubstitution_Release(sub);
    }
    if (FAILED(hr)) {
      return hr;
    }
    if (!n) {
      return E_INVALIDARG;
    }
    position += n;
    length -= n;
  }
  return S_OK;
}

/* Simple cmap runs only. Reject shaping options which require OpenType lookups. */
D2D_API HRESULT da_GetGlyphs(
    IDWriteTextAnalyzer *This, const WCHAR *text, UINT32 length,
    IDWriteFontFace *font_face, BOOL is_sideways, BOOL is_rtl,
    const DWRITE_SCRIPT_ANALYSIS *analysis, const WCHAR *locale,
    IDWriteNumberSubstitution *substitution,
    const DWRITE_TYPOGRAPHIC_FEATURES **features, const UINT32 *feature_range_len,
    UINT32 feature_ranges, UINT32 max_glyph_count, UINT16 *clustermap,
    DWRITE_SHAPING_TEXT_PROPERTIES *text_props, UINT16 *glyph_indices,
    DWRITE_SHAPING_GLYPH_PROPERTIES *glyph_props, UINT32 *actual_glyph_count) {
  (void)This;
  (void)locale;
  (void)features;
  (void)feature_range_len;
  if (!actual_glyph_count || !font_face || !analysis ||
      (length &&
       (!text || !clustermap || !text_props || !glyph_indices || !glyph_props))) {
    return E_INVALIDARG;
  }
  *actual_glyph_count = 0;
  if (is_sideways || is_rtl || feature_ranges || substitution ||
      analysis->script == 3) {
    return E_NOTIMPL;
  }
  UINT32 n = 0;
  for (UINT32 i = 0; i < length; ++i) {
    if (n >= max_glyph_count || n > 65535) {
      return (HRESULT)0x8007007a;
    }
    UINT32 cp = text[i];
    clustermap[i] = (UINT16)n;
    memset(text_props + i, 0, sizeof *text_props);
    if (cp >= 0xd800 && cp <= 0xdbff && i + 1 < length && text[i + 1] >= 0xdc00 &&
        text[i + 1] <= 0xdfff) {
      ++i;
      cp = 0x10000 + ((cp - 0xd800) << 10) + text[i] - 0xdc00;
      clustermap[i] = (UINT16)n;
      memset(text_props + i, 0, sizeof *text_props);
    }
    HRESULT hr = IDWriteFontFace_GetGlyphIndices(font_face, &cp, 1, glyph_indices + n);
    if (FAILED(hr)) {
      return hr;
    }
    memset(glyph_props + n, 0, sizeof *glyph_props);
    glyph_props[n].isClusterStart = 1;
    glyph_props[n].justification = cp == 32 ? 4 : 2;
    glyph_props[n].isZeroWidthSpace =
        cp == 0x200b || analysis->shapes == DWRITE_SCRIPT_SHAPES_NO_VISUAL;
    text_props[i].canBreakShapingAfter = 1;
    ++n;
  }
  *actual_glyph_count = n;
  return S_OK;
}

D2D_API HRESULT da_advances(IDWriteFontFace *face, FLOAT em, FLOAT scale, BOOL snap,
                            UINT32 n, const UINT16 *ids,
                            const DWRITE_SHAPING_GLYPH_PROPERTIES *gp, FLOAT *adv,
                            DWRITE_GLYPH_OFFSET *offset) {
  if (!face || !(em > 0) || !(scale > 0) || (n && (!ids || !gp || !adv || !offset))) {
    return E_INVALIDARG;
  }
  DWRITE_FONT_METRICS fm;
  IDWriteFontFace_GetMetrics(face, &fm);
  if (!fm.designUnitsPerEm) {
    return E_INVALIDARG;
  }
  for (UINT32 i = 0; i < n; ++i) {
    DWRITE_GLYPH_METRICS gm;
    HRESULT hr = IDWriteFontFace_GetDesignGlyphMetrics(face, ids + i, 1, &gm, FALSE);
    if (FAILED(hr)) {
      return hr;
    }
    FLOAT w = gp[i].isZeroWidthSpace ? 0 : em * gm.advanceWidth / fm.designUnitsPerEm;
    adv[i] = snap ? (FLOAT)(floor(w * scale + 0.5) / scale) : w;
    offset[i].advanceOffset = 0;
    offset[i].ascenderOffset = 0;
  }
  return S_OK;
}

D2D_API HRESULT da_GetGlyphPlacements(
    IDWriteTextAnalyzer *This, const WCHAR *text, const UINT16 *clustermap,
    DWRITE_SHAPING_TEXT_PROPERTIES *props, UINT32 text_len, const UINT16 *glyph_indices,
    const DWRITE_SHAPING_GLYPH_PROPERTIES *glyph_props, UINT32 glyph_count,
    IDWriteFontFace *font_face, FLOAT fontEmSize, BOOL is_sideways, BOOL is_rtl,
    const DWRITE_SCRIPT_ANALYSIS *analysis, const WCHAR *locale,
    const DWRITE_TYPOGRAPHIC_FEATURES **features, const UINT32 *feature_range_len,
    UINT32 feature_ranges, FLOAT *glyph_advances, DWRITE_GLYPH_OFFSET *glyph_offsets) {
  (void)This;
  (void)text;
  (void)clustermap;
  (void)props;
  (void)text_len;
  (void)analysis;
  (void)locale;
  (void)features;
  (void)feature_range_len;
  if (feature_ranges || is_sideways || is_rtl) {
    return E_NOTIMPL;
  }
  return da_advances(font_face, fontEmSize, 1, FALSE, glyph_count, glyph_indices,
                     glyph_props, glyph_advances, glyph_offsets);
}

D2D_API HRESULT da_GetGdiCompatibleGlyphPlacements(
    IDWriteTextAnalyzer *This, const WCHAR *text, const UINT16 *clustermap,
    DWRITE_SHAPING_TEXT_PROPERTIES *props, UINT32 text_len, const UINT16 *glyph_indices,
    const DWRITE_SHAPING_GLYPH_PROPERTIES *glyph_props, UINT32 glyph_count,
    IDWriteFontFace *font_face, FLOAT fontEmSize, FLOAT pixels_per_dip,
    const DWRITE_MATRIX *transform, BOOL use_gdi_natural, BOOL is_sideways, BOOL is_rtl,
    const DWRITE_SCRIPT_ANALYSIS *analysis, const WCHAR *locale,
    const DWRITE_TYPOGRAPHIC_FEATURES **features, const UINT32 *feature_range_lengths,
    UINT32 feature_ranges, FLOAT *glyph_advances, DWRITE_GLYPH_OFFSET *glyph_offsets) {
  (void)This;
  (void)text;
  (void)clustermap;
  (void)props;
  (void)text_len;
  (void)analysis;
  (void)locale;
  (void)features;
  (void)feature_range_lengths;
  if (feature_ranges || is_sideways || is_rtl) {
    return E_NOTIMPL;
  }
  FLOAT scale = pixels_per_dip;
  if (transform) {
    scale *=
        (FLOAT)sqrt(transform->m11 * transform->m11 + transform->m12 * transform->m12);
  }
  return da_advances(font_face, fontEmSize, scale, !use_gdi_natural, glyph_count,
                     glyph_indices, glyph_props, glyph_advances, glyph_offsets);
}
DW_OBJECT(IDWriteTextAnalyzer, dw_analyzer)
static const IDWriteTextAnalyzerVtbl dw_analyzer_methods = {
    dw_analyzer_query,
    dw_analyzer_add_ref,
    dw_analyzer_release,
    da_AnalyzeScript,
    da_AnalyzeBidi,
    da_AnalyzeNumberSubstitution,
    da_AnalyzeLineBreakpoints,
    da_GetGlyphs,
    da_GetGlyphPlacements,
    da_GetGdiCompatibleGlyphPlacements};

D2D_API HRESULT dw_create_analyzer(IDWriteFactory *f, IDWriteTextAnalyzer **out) {
  (void)f;
  if (!out) {
    return E_POINTER;
  }
  *out = (IDWriteTextAnalyzer *)d2d_object(sizeof(D2dObject), &dw_analyzer_methods,
                                           dw_analyzer_iids);
  return *out ? S_OK : E_OUTOFMEMORY;
}
#endif
