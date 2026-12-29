/* DirectWrite 1.0 layout. Reuse the portable format prefix and COM ownership
 * helpers. Keep UTF-16 offsets independent of host wchar_t and font APIs. */
#ifndef ZIRAN_DWRITE_LAYOUT_H
#define ZIRAN_DWRITE_LAYOUT_H
#include "text_renderer.h"

typedef enum {
  DL_FAMILY,
  DL_LOCALE,
  DL_WEIGHT,
  DL_STYLE,
  DL_STRETCH,
  DL_SIZE,
  DL_UNDERLINE,
  DL_COLLECTION,
  DL_INLINE,
  DL_TYPOGRAPHY,
  DL_STRIKE,
  DL_EFFECT,
  DL_COUNT
} DwProperty;

typedef union {
  UINT32 number;
  FLOAT size;
  WCHAR *name;
  IUnknown *object;
} DwValue;

typedef struct DwSpan {
  UINT32 start;
  DwValue value;
  struct DwSpan *next;
} DwSpan;

typedef struct {
  DwTextFormat format;
  WCHAR *text;
  UINT32 length;
  FLOAT width, height, scale;
  DWRITE_MEASURING_MODE mode;
  DwSpan spans[DL_COUNT];
} DwLayout;

D2D_API int dl_object(DwProperty k) {
  return k >= DL_COLLECTION && k != DL_STRIKE;
}

D2D_API void dl_clear(DwProperty k, DwValue v) {
  if (k <= DL_LOCALE) {
    free(v.name);
  } else if (dl_object(k) && v.object) {
    IUnknown_Release(v.object);
  }
}

D2D_API BOOL dl_retain(DwProperty k, DwValue *v) {
  if (k <= DL_LOCALE) {
    v->name = dw_wide_copy(v->name);
    return v->name != NULL;
  }
  if (dl_object(k) && v->object) {
    IUnknown_AddRef(v->object);
  }
  return TRUE;
}

D2D_API BOOL dl_equal(DwProperty k, DwValue a, DwValue b) {
  if (k <= DL_LOCALE) {
    size_t n = d2d_wide_length(a.name);
    return n == d2d_wide_length(b.name) && !memcmp(a.name, b.name, n * sizeof(WCHAR));
  }
  if (dl_object(k)) {
    return a.object == b.object;
  }
  return k == DL_SIZE ? a.size == b.size : a.number == b.number;
}

D2D_API DwSpan *dl_find(DwSpan *s, UINT32 pos) {
  while (s->next && s->next->start <= pos) {
    s = s->next;
  }
  return s;
}

D2D_API DwSpan *dl_split(DwSpan *s, DwProperty k, UINT32 pos) {
  s = dl_find(s, pos);
  if (s->start == pos) {
    return s;
  }
  DwSpan *n = malloc(sizeof *n);
  if (!n) {
    return NULL;
  }
  *n = *s;
  if (!dl_retain(k, &n->value)) {
    free(n);
    return NULL;
  }
  n->start = pos;
  s->next = n;
  return n;
}

D2D_API void dl_remove_next(DwSpan *s, DwProperty k) {
  DwSpan *n = s->next;
  s->next = n->next;
  dl_clear(k, n->value);
  free(n);
}

D2D_API HRESULT dl_set(IDWriteTextLayout *self, DwProperty k, DwValue v,
                       DWRITE_TEXT_RANGE r) {
  if (!r.length || r.startPosition == UINT32_MAX) {
    return S_OK;
  }
  UINT32 end =
      r.length > UINT32_MAX - r.startPosition ? UINT32_MAX : r.startPosition + r.length;
  DwSpan *head = &((DwLayout *)self)->spans[k];
  if (!dl_retain(k, &v)) {
    return E_OUTOFMEMORY;
  }
  DwSpan *s = dl_split(head, k, r.startPosition);
  if (!s || (end != UINT32_MAX && !dl_split(s, k, end))) {
    dl_clear(k, v);
    return E_OUTOFMEMORY;
  }
  while (s->next && s->next->start < end) {
    dl_remove_next(s, k);
  }
  dl_clear(k, s->value);
  s->value = v;
  for (s = head; s->next;) {
    if (dl_equal(k, s->value, s->next->value)) {
      dl_remove_next(s, k);
    } else {
      s = s->next;
    }
  }
  return S_OK;
}

/* Wine reports the common run for font properties, but separate ranges
 * for decoration and drawing effects. The last run extends beyond the text. */
D2D_API DwValue dl_get(IDWriteTextLayout *self, DwProperty k, UINT32 pos,
                       DWRITE_TEXT_RANGE *range) {
  DwLayout *l = (DwLayout *)self;
  DwSpan *s = dl_find(&l->spans[k], pos);
  if (range) {
    UINT32 start = s->start, end = s->next ? s->next->start : UINT32_MAX;
    if (k <= DL_SIZE || k == DL_COLLECTION || k == DL_INLINE || k == DL_TYPOGRAPHY) {
      for (int i = 0; i <= DL_TYPOGRAPHY; i++) {
        if (i == DL_UNDERLINE) {
          continue;
        }
        DwSpan *a = dl_find(&l->spans[i], pos);
        if (a->start > start) {
          start = a->start;
        }
        if (a->next && a->next->start < end) {
          end = a->next->start;
        }
      }
    }
    *range = (DWRITE_TEXT_RANGE){start, end - start};
  }
  return s->value;
}

#define DL_SCALAR(Name, Type, key, field, valid)                                       \
  D2D_API HRESULT dl_Set##Name(IDWriteTextLayout *l, Type v, DWRITE_TEXT_RANGE r) {    \
    if (!(valid))                                                                      \
      return E_INVALIDARG;                                                             \
    return dl_set(l, key, (DwValue){.field = v}, r);                                   \
  }                                                                                    \
  D2D_API HRESULT dl_Get##Name(IDWriteTextLayout *l, UINT32 pos, Type *v,              \
                               DWRITE_TEXT_RANGE *r) {                                 \
    if (!v)                                                                            \
      return E_POINTER;                                                                \
    *v = (Type)dl_get(l, key, pos, r).field;                                           \
    return S_OK;                                                                       \
  }
DL_SCALAR(FontWeight, DWRITE_FONT_WEIGHT, DL_WEIGHT, number, v >= 1 && v <= 999)
DL_SCALAR(FontStyle, DWRITE_FONT_STYLE, DL_STYLE, number, (unsigned)v <= 2)
DL_SCALAR(FontStretch, DWRITE_FONT_STRETCH, DL_STRETCH, number, v >= 1 && v <= 9)
DL_SCALAR(FontSize, FLOAT, DL_SIZE, size, v > 0)
DL_SCALAR(Underline, BOOL, DL_UNDERLINE, number, TRUE)
DL_SCALAR(Strikethrough, BOOL, DL_STRIKE, number, TRUE)
#undef DL_SCALAR
#define DL_OBJECT(Name, Type, key)                                                     \
  D2D_API HRESULT dl_Set##Name(IDWriteTextLayout *l, Type *v, DWRITE_TEXT_RANGE r) {   \
    if (key == DL_COLLECTION && !v)                                                    \
      return E_INVALIDARG;                                                             \
    return dl_set(l, key, (DwValue){.object = (IUnknown *)v}, r);                      \
  }                                                                                    \
  D2D_API HRESULT dl_Get##Name(IDWriteTextLayout *l, UINT32 pos, Type **v,             \
                               DWRITE_TEXT_RANGE *r) {                                 \
    if (!v)                                                                            \
      return E_POINTER;                                                                \
    IUnknown *o = dl_get(l, key, pos, r).object;                                       \
    if (o)                                                                             \
      IUnknown_AddRef(o);                                                              \
    *v = (Type *)o;                                                                    \
    return key == DL_COLLECTION && !o ? E_NOTIMPL : S_OK;                              \
  }
DL_OBJECT(FontCollection, IDWriteFontCollection, DL_COLLECTION)
DL_OBJECT(InlineObject, IDWriteInlineObject, DL_INLINE)
DL_OBJECT(Typography, IDWriteTypography, DL_TYPOGRAPHY)
DL_OBJECT(DrawingEffect, IUnknown, DL_EFFECT)
#undef DL_OBJECT
#define DL_NAME(Name, key)                                                             \
  D2D_API HRESULT dl_Set##Name(IDWriteTextLayout *l, const WCHAR *v,                   \
                               DWRITE_TEXT_RANGE r) {                                  \
    if (!v)                                                                            \
      return E_INVALIDARG;                                                             \
    return dl_set(l, key, (DwValue){.name = (WCHAR *)v}, r);                           \
  }                                                                                    \
  D2D_API HRESULT dl_Get##Name##Length(IDWriteTextLayout *l, UINT32 pos, UINT32 *v,    \
                                       DWRITE_TEXT_RANGE *r) {                         \
    if (!v)                                                                            \
      return E_POINTER;                                                                \
    *v = (UINT32)d2d_wide_length(dl_get(l, key, pos, r).name);                         \
    return S_OK;                                                                       \
  }                                                                                    \
  D2D_API HRESULT dl_Get##Name(IDWriteTextLayout *l, UINT32 pos, WCHAR *v,             \
                               UINT32 count, DWRITE_TEXT_RANGE *r) {                   \
    return dw_copy_name(dl_get(l, key, pos, r).name, v, count);                        \
  }
DL_NAME(FontFamilyName, DL_FAMILY)
DL_NAME(LocaleName, DL_LOCALE)
#undef DL_NAME

D2D_API HRESULT dl_SetMaxWidth(IDWriteTextLayout *l, FLOAT w) {
  if (!(w >= 0)) {
    return E_INVALIDARG;
  }
  ((DwLayout *)l)->width = w;
  return S_OK;
}

D2D_API HRESULT dl_SetMaxHeight(IDWriteTextLayout *l, FLOAT h) {
  if (!(h >= 0)) {
    return E_INVALIDARG;
  }
  ((DwLayout *)l)->height = h;
  return S_OK;
}

D2D_API FLOAT dl_GetMaxWidth(IDWriteTextLayout *l) {
  return ((DwLayout *)l)->width;
}

D2D_API FLOAT dl_GetMaxHeight(IDWriteTextLayout *l) {
  return ((DwLayout *)l)->height;
}

/* A single geometry pass feeds measurements, carets and selections. */
typedef struct {
  DWRITE_CLUSTER_METRICS metric;
  DWRITE_HIT_TEST_METRICS hit;
  FLOAT ascent, descent;
  UINT16 glyph;
  DWRITE_OVERHANG_METRICS ink;
  IDWriteInlineObject *object;
  BOOL breakBefore, breakAfter;
} DwCell;

typedef struct {
  DWRITE_LINE_METRICS metric;
  UINT32 first, end;
  FLOAT top, left, width;
} DwRow;

typedef struct {
  DwCell *cells;
  DwRow *rows;
  UINT32 count;
  DWRITE_TEXT_METRICS metrics;
  FLOAT minimum;
} DwGeometry;

D2D_API void dl_free_geometry(DwGeometry *g) {
  for (UINT32 i = 0; i < g->count; i++) {
    if (g->cells[i].object) {
      IDWriteInlineObject_Release(g->cells[i].object);
    }
  }
  free(g->cells);
  free(g->rows);
}

/* Without a resolved font face, measure in em units. */
D2D_API FLOAT dl_advance(UINT32 c, FLOAT em) {
  if (c == 0xad || c == 0x200b) {
    return 0;
  }
  if (c >= 0x2e80) {
    return em;
  }
  if (c == ' ' || c == 'i' || c == 'l' || c == '.') {
    return em * .28f;
  }
  if (c == 'w' || c == 'm' || c == 'W' || c == 'M') {
    return em * .85f;
  }
  return em * .55f;
}

/* Resolve once per formatting run using the application's collection. */
D2D_API IDWriteFontFace *dl_face(IDWriteTextLayout *self, UINT32 pos,
                                 DWRITE_TEXT_RANGE *run) {
  IDWriteFontCollection *collection =
      (IDWriteFontCollection *)dl_get(self, DL_COLLECTION, pos, run).object;
  if (!collection) {
    return NULL;
  }
  UINT32 index;
  BOOL found;
  IDWriteFontFamily *family = NULL;
  IDWriteFont *font = NULL;
  IDWriteFontFace *face = NULL;
  if (FAILED(IDWriteFontCollection_FindFamilyName(
          collection, dl_get(self, DL_FAMILY, pos, NULL).name, &index, &found)) ||
      !found ||
      FAILED(IDWriteFontCollection_GetFontFamily(collection, index, &family))) {
    return NULL;
  }
  HRESULT hr = IDWriteFontFamily_GetFirstMatchingFont(
      family, (DWRITE_FONT_WEIGHT)dl_get(self, DL_WEIGHT, pos, NULL).number,
      (DWRITE_FONT_STRETCH)dl_get(self, DL_STRETCH, pos, NULL).number,
      (DWRITE_FONT_STYLE)dl_get(self, DL_STYLE, pos, NULL).number, &font);
  IDWriteFontFamily_Release(family);
  if (SUCCEEDED(hr)) {
    hr = IDWriteFont_CreateFontFace(font, &face);
    IDWriteFont_Release(font);
  }
  return SUCCEEDED(hr) ? face : NULL;
}

D2D_API HRESULT dl_geometry(IDWriteTextLayout *self, DwGeometry *g) {
  DwLayout *l = (DwLayout *)self;
  DwTextFormat *f = &l->format;
  DWRITE_TEXT_METRICS *m = &g->metrics;
  *g = (DwGeometry){0};
  if (l->length == UINT32_MAX) {
    return E_OUTOFMEMORY;
  }
  g->cells = calloc(l->length + 1, sizeof *g->cells);
  g->rows = calloc(l->length + 1, sizeof *g->rows);
  if (!g->cells || !g->rows) {
    dl_free_geometry(g);
    return E_OUTOFMEMORY;
  }
  m->layoutWidth = l->width;
  m->layoutHeight = l->height;
  m->maxBidiReorderingDepth = 1;
  FLOAT word = 0;
  IDWriteFontFace *face = NULL;
  DWRITE_FONT_METRICS fm = {0};
  DWRITE_TEXT_RANGE run = {0};
  BOOL rtl = f->reading == DWRITE_READING_DIRECTION_RIGHT_TO_LEFT;
  for (UINT32 p = 0; p < l->length;) {
    DwCell *cell = &g->cells[g->count++];
    DWRITE_CLUSTER_METRICS *c = &cell->metric;
    UINT32 start = p, ch = l->text[p++];
    DwSpan *span = dl_find(&l->spans[DL_INLINE], start);
    cell->object = (IDWriteInlineObject *)span->value.object;
    if (cell->object) {
      IDWriteInlineObject_AddRef(cell->object);
      UINT32 limit =
          span->next && span->next->start < l->length ? span->next->start : l->length;
      p = limit - start > UINT16_MAX ? start + UINT16_MAX : limit;
      DWRITE_INLINE_OBJECT_METRICS im = {0};
      DWRITE_BREAK_CONDITION before = DWRITE_BREAK_CONDITION_NEUTRAL,
                             after = DWRITE_BREAK_CONDITION_NEUTRAL;
      IDWriteInlineObject_GetMetrics(cell->object, &im);
      IDWriteInlineObject_GetBreakConditions(cell->object, &before, &after);
      cell->ascent = im.baseline;
      cell->descent = im.height - im.baseline;
      c->length = (UINT16)(p - start);
      c->width = im.width;
      cell->breakBefore = before == DWRITE_BREAK_CONDITION_MUST_BREAK;
      cell->breakAfter = after == DWRITE_BREAK_CONDITION_MUST_BREAK;
      if (g->count > 1 && before != DWRITE_BREAK_CONDITION_NEUTRAL) {
        g->cells[g->count - 2].metric.canWrapLineAfter =
            before != DWRITE_BREAK_CONDITION_MAY_NOT_BREAK;
      }
      c->canWrapLineAfter = after != DWRITE_BREAK_CONDITION_MAY_NOT_BREAK;
      cell->hit = (DWRITE_HIT_TEST_METRICS){start, c->length, 0,     0,    c->width,
                                            0,     rtl,       FALSE, FALSE};
    } else {
      if (ch == '\r' && p < l->length && l->text[p] == '\n') {
        p++;
      } else if (ch >= 0xd800 && ch <= 0xdbff && p < l->length &&
                 l->text[p] >= 0xdc00 && l->text[p] <= 0xdfff) {
        ch = 0x10000 + (ch - 0xd800) * 1024 + l->text[p++] - 0xdc00;
      }
      c->isNewline = ch == '\r' || ch == '\n' || ch == 0x2028 || ch == 0x2029;
      if (!c->isNewline) {
        while (p < l->length && p - start < UINT16_MAX && l->text[p] >= 0x300 &&
               l->text[p] <= 0x36f) {
          p++;
        }
      }
      c->length = (UINT16)(p - start);
      c->isWhitespace = ch == ' ' || ch == '\t' || ch == 0x3000;
      c->isSoftHyphen = ch == 0xad;
      c->isRightToLeft = rtl;
      c->canWrapLineAfter = c->isWhitespace || c->isNewline || c->isSoftHyphen ||
                            ch == '-' || ch == 0x200b || ch >= 0x2e80 || p == l->length;
      if (start >= run.startPosition + run.length) {
        if (face) {
          IDWriteFontFace_Release(face);
        }
        face = dl_face(self, start, &run);
        if (face) {
          IDWriteFontFace_GetMetrics(face, &fm);
        }
      }
      FLOAT em = dl_get(self, DL_SIZE, start, NULL).size;
      cell->ascent = em * .95f;
      cell->descent = em * .25f;
      c->width = c->isNewline ? 0 : dl_advance(ch, em);
      if (face && fm.designUnitsPerEm) {
        FLOAT unit = em / fm.designUnitsPerEm;
        cell->ascent = fm.ascent * unit;
        cell->descent = fm.descent * unit;
        UINT16 glyph;
        DWRITE_GLYPH_METRICS gm;
        if (!c->isNewline && !c->isSoftHyphen && ch != 0x200b &&
            SUCCEEDED(IDWriteFontFace_GetGlyphIndices(face, &ch, 1, &glyph)) &&
            SUCCEEDED(
                IDWriteFontFace_GetDesignGlyphMetrics(face, &glyph, 1, &gm, FALSE))) {
          c->width = gm.advanceWidth * unit;
          cell->glyph = glyph;
          cell->ink = (DWRITE_OVERHANG_METRICS){
              gm.leftSideBearing * unit,
              (gm.topSideBearing - gm.verticalOriginY) * unit,
              ((FLOAT)gm.advanceWidth - gm.rightSideBearing) * unit,
              ((FLOAT)gm.advanceHeight - gm.verticalOriginY - gm.bottomSideBearing) *
                  unit};
        }
      }
      if (l->scale > 0) {
        c->width = floorf(c->width * l->scale + .5f) / l->scale;
      }
      cell->hit = (DWRITE_HIT_TEST_METRICS){
          start,    c->length, 0,   0,
          c->width, 0,         rtl, !dl_get(self, DL_INLINE, start, NULL).object,
          FALSE};
    }
    if (!c->isWhitespace) {
      word += c->width;
    }
    if (c->canWrapLineAfter) {
      if (word > g->minimum) {
        g->minimum = word;
      }
      word = 0;
    }
  }
  if (face) {
    IDWriteFontFace_Release(face);
  }
  UINT32 first = 0;
  for (;;) {
    DwRow *row = &g->rows[m->lineCount++];
    DWRITE_LINE_METRICS *line = &row->metric;
    row->first = first;
    UINT32 end = first, br = first;
    FLOAT x = 0;
    while (end < g->count) {
      DwCell *cell = &g->cells[end];
      DWRITE_CLUSTER_METRICS *c = &cell->metric;
      if (cell->breakBefore && end > first) {
        break;
      }
      if (!cell->object && l->text[cell->hit.textPosition] == '\t' && f->tab > 0) {
        c->width = f->tab - fmodf(x, f->tab);
      }
      if (f->wrapping != DWRITE_WORD_WRAPPING_NO_WRAP && end > first &&
          !c->isWhitespace && !c->isNewline && x + c->width > l->width) {
        if (br > first) {
          end = br;
        }
        break;
      }
      x += c->width;
      end++;
      if (c->canWrapLineAfter) {
        br = end;
      }
      if (c->isNewline || cell->breakAfter) {
        break;
      }
    }
    row->end = end;
    x = 0;
    FLOAT ascent = end == first ? f->size * .95f : 0,
          descent = end == first ? f->size * .25f : 0;
    for (UINT32 i = first; i < end; i++) {
      DwCell *cell = &g->cells[i];
      DWRITE_CLUSTER_METRICS *c = &cell->metric;
      if (cell->ascent > ascent) {
        ascent = cell->ascent;
      }
      if (cell->descent > descent) {
        descent = cell->descent;
      }
      line->length += c->length;
      x += c->width;
      if (c->isNewline) {
        line->newlineLength = c->length;
      }
      if (c->isWhitespace || c->isNewline) {
        line->trailingWhitespaceLength += c->length;
      } else {
        row->width = x;
        line->trailingWhitespaceLength = 0;
      }
    }
    BOOL uniform = f->spacing_method == DWRITE_LINE_SPACING_METHOD_UNIFORM;
    line->height = uniform ? f->spacing : ascent + descent;
    line->baseline = uniform ? f->baseline : ascent;
    row->top = m->height;
    m->height += line->height;
    if (row->width > m->width) {
      m->width = row->width;
    }
    if (x > m->widthIncludingTrailingWhitespace) {
      m->widthIncludingTrailingWhitespace = x;
    }
    FLOAT spare = l->width - row->width;
    row->left =
        f->alignment == DWRITE_TEXT_ALIGNMENT_CENTER
            ? spare / 2
            : ((f->alignment == DWRITE_TEXT_ALIGNMENT_TRAILING) != rtl ? spare : 0);
    if (m->lineCount == 1 || row->left < m->left) {
      m->left = row->left;
    }
    if (end == g->count && !line->newlineLength) {
      break;
    }
    first = end;
  }
  FLOAT spare = l->height - m->height;
  m->top = f->paragraph == DWRITE_PARAGRAPH_ALIGNMENT_CENTER ? spare / 2
           : f->paragraph == DWRITE_PARAGRAPH_ALIGNMENT_FAR  ? spare
                                                             : 0;
  for (UINT32 j = 0; j < m->lineCount; j++) {
    DwRow *row = &g->rows[j];
    row->top += m->top;
    FLOAT x = row->left + (rtl ? row->width : 0);
    for (UINT32 i = row->first; i < row->end; i++) {
      DwCell *cell = &g->cells[i];
      cell->hit.width = cell->metric.width;
      cell->hit.left = rtl ? x - cell->hit.width : x;
      cell->hit.top = row->top;
      cell->hit.height = row->metric.height;
      x += rtl ? -cell->hit.width : cell->hit.width;
    }
  }
  return S_OK;
}

#define DL_MEASURE()                                                                   \
  DwGeometry g;                                                                        \
  HRESULT hr = dl_geometry(self, &g);                                                  \
  if (FAILED(hr))                                                                      \
  return hr

D2D_API HRESULT dl_GetMetrics(IDWriteTextLayout *self, DWRITE_TEXT_METRICS *out) {
  if (!out) {
    return E_POINTER;
  }
  DL_MEASURE();
  *out = g.metrics;
  dl_free_geometry(&g);
  return S_OK;
}

D2D_API HRESULT dl_DetermineMinWidth(IDWriteTextLayout *self, FLOAT *out) {
  if (!out) {
    return E_POINTER;
  }
  DL_MEASURE();
  *out = g.minimum;
  dl_free_geometry(&g);
  return S_OK;
}

#define DL_METRICS(Name, Type, array, total)                                           \
  D2D_API HRESULT dl_Get##Name##Metrics(IDWriteTextLayout *self, Type *out,            \
                                        UINT32 cap, UINT32 *n) {                       \
    if (!n || (!out && cap))                                                           \
      return E_POINTER;                                                                \
    DL_MEASURE();                                                                      \
    *n = g.total;                                                                      \
    for (UINT32 i = 0; i < cap && i < *n; i++)                                         \
      out[i] = g.array[i].metric;                                                      \
    dl_free_geometry(&g);                                                              \
    return cap < *n ? (HRESULT)0x8007007a : S_OK;                                      \
  }
DL_METRICS(Line, DWRITE_LINE_METRICS, rows, metrics.lineCount)
DL_METRICS(Cluster, DWRITE_CLUSTER_METRICS, cells, count)
#undef DL_METRICS

D2D_API DWRITE_HIT_TEST_METRICS dl_empty_hit(DwLayout *l, DwRow *row) {
  return (DWRITE_HIT_TEST_METRICS){l->length,         0,    row->left,
                                   row->top,          0,    row->metric.height,
                                   l->format.reading, TRUE, FALSE};
}

D2D_API HRESULT dl_HitTestTextPosition(IDWriteTextLayout *self, UINT32 pos,
                                       BOOL trailing, FLOAT *x, FLOAT *y,
                                       DWRITE_HIT_TEST_METRICS *out) {
  if (!x || !y || !out) {
    return E_POINTER;
  }
  DL_MEASURE();
  DwRow *last = &g.rows[g.metrics.lineCount - 1];
  if (last->first == last->end && pos >= ((DwLayout *)self)->length) {
    *out = dl_empty_hit((DwLayout *)self, last);
  } else {
    UINT32 i = 0;
    while (i + 1 < g.count && g.cells[i + 1].hit.textPosition <= pos) {
      i++;
    }
    *out = g.cells[i].hit;
    if (pos >= ((DwLayout *)self)->length) {
      trailing = TRUE;
    }
  }
  *x = out->left + ((!!trailing != !!out->bidiLevel) ? out->width : 0);
  *y = out->top;
  dl_free_geometry(&g);
  return S_OK;
}

D2D_API HRESULT dl_HitTestPoint(IDWriteTextLayout *self, FLOAT x, FLOAT y,
                                BOOL *trailing, BOOL *inside,
                                DWRITE_HIT_TEST_METRICS *out) {
  if (!trailing || !inside || !out) {
    return E_POINTER;
  }
  DL_MEASURE();
  UINT32 j = 0;
  while (j + 1 < g.metrics.lineCount && g.rows[j + 1].top <= y) {
    j++;
  }
  DwRow *row = &g.rows[j];
  *out = dl_empty_hit((DwLayout *)self, row);
  FLOAT best = INFINITY;
  for (UINT32 i = row->first; i < row->end; i++) {
    DWRITE_HIT_TEST_METRICS h = g.cells[i].hit;
    FLOAT dist = fabsf(x - h.left - h.width / 2) - h.width / 2;
    if (dist < best) {
      best = dist;
      *out = h;
    }
    if (x >= h.left && x < h.left + h.width) {
      *out = h;
      break;
    }
  }
  *inside = y >= out->top && y < out->top + out->height && x >= out->left &&
            x < out->left + out->width;
  *trailing = out->width > 0 && ((x >= out->left + out->width / 2) != !!out->bidiLevel);
  dl_free_geometry(&g);
  return S_OK;
}

D2D_API HRESULT dl_HitTestTextRange(IDWriteTextLayout *self, UINT32 pos, UINT32 len,
                                    FLOAT x, FLOAT y, DWRITE_HIT_TEST_METRICS *out,
                                    UINT32 cap, UINT32 *n) {
  if (!n || (!out && cap)) {
    return E_POINTER;
  }
  *n = 0;
  if (!len) {
    return S_OK;
  }
  DL_MEASURE();
  for (UINT32 j = 0; j < g.metrics.lineCount; j++) {
    DwRow *row = &g.rows[j];
    DWRITE_HIT_TEST_METRICS h = {0};
    for (UINT32 i = row->first; i < row->end; i++) {
      DWRITE_HIT_TEST_METRICS a = g.cells[i].hit;
      if (a.textPosition + a.length <= pos || a.textPosition >= (UINT64)pos + len) {
        continue;
      }
      if (!h.length) {
        h = a;
      } else {
        h.length += a.length;
        h.width += a.width;
        if (a.left < h.left) {
          h.left = a.left;
        }
      }
    }
    if (h.length) {
      h.left += x;
      h.top += y;
      if (*n < cap) {
        out[*n] = h;
      }
      (*n)++;
    }
  }
  dl_free_geometry(&g);
  return *n > cap ? (HRESULT)0x8007007a : S_OK;
}

#undef DL_MEASURE

/* Each run stops at a formatting, effect, decoration or line boundary. */
D2D_API HRESULT dl_draw_run(IDWriteTextLayout *self, void *ctx,
                            IDWriteTextRenderer *renderer, DwCell *cells, UINT32 *index,
                            UINT32 end, FLOAT x, FLOAT y) {
  DwLayout *layout = (DwLayout *)self;
  UINT32 first = *index, pos = cells[first].hit.textPosition;
  DWRITE_TEXT_RANGE range;
  IDWriteFontFace *face = dl_face(self, pos, &range);
  if (!face) {
    return E_NOTIMPL;
  }
  UINT32 limit = range.startPosition + range.length;
  DwProperty boundaries[] = {DL_UNDERLINE, DL_STRIKE, DL_EFFECT};
  for (unsigned i = 0; i < 3; i++) {
    DwSpan *s = dl_find(&layout->spans[boundaries[i]], pos);
    if (s->next && s->next->start < limit) {
      limit = s->next->start;
    }
  }
  UINT32 stop = first + 1;
  while (stop < end && stop - first < UINT16_MAX && !cells[stop].metric.isNewline &&
         !cells[stop].object && cells[stop].hit.textPosition < limit) {
    stop++;
  }
  UINT32 count = stop - first,
         length = cells[stop - 1].hit.textPosition + cells[stop - 1].hit.length - pos;
  UINT16 *ids = calloc(count, sizeof *ids), *map = calloc(length, sizeof *map);
  FLOAT *advances = calloc(count, sizeof *advances);
  DWRITE_GLYPH_OFFSET *offsets = calloc(count, sizeof *offsets);
  HRESULT hr = E_OUTOFMEMORY;
  if (ids && map && advances && offsets) {
    FLOAT width = 0;
    for (UINT32 i = 0; i < count; i++) {
      DwCell *cell = &cells[first + i];
      ids[i] = cell->glyph;
      advances[i] = cell->metric.width;
      width += advances[i];
      for (UINT32 j = 0; j < cell->hit.length; j++) {
        map[cell->hit.textPosition - pos + j] = (UINT16)i;
      }
    }
    FLOAT em = dl_get(self, DL_SIZE, pos, NULL).size;
    IUnknown *effect = dl_get(self, DL_EFFECT, pos, NULL).object;
    BOOL under = dl_get(self, DL_UNDERLINE, pos, NULL).number != 0,
         strike = dl_get(self, DL_STRIKE, pos, NULL).number != 0;
    WCHAR *locale = dw_wide_copy(dl_get(self, DL_LOCALE, pos, NULL).name);
    if (locale) {
      if (effect) {
        IUnknown_AddRef(effect);
      }
      DWRITE_GLYPH_RUN run = {face,     em,      count, ids,
                              advances, offsets, FALSE, cells[first].hit.bidiLevel};
      DWRITE_GLYPH_RUN_DESCRIPTION desc = {locale, layout->text + pos, length, map,
                                           pos};
      hr = IDWriteTextRenderer_DrawGlyphRun(renderer, ctx, x, y, layout->mode, &run,
                                            &desc, effect);
      if (SUCCEEDED(hr) && (under || strike)) {
        DWRITE_FONT_METRICS fm;
        IDWriteFontFace_GetMetrics(face, &fm);
        FLOAT unit = fm.designUnitsPerEm ? em / fm.designUnitsPerEm : 0;
        if (under) {
          DWRITE_UNDERLINE u = {width,
                                fm.underlineThickness * unit,
                                -fm.underlinePosition * unit,
                                (fm.ascent + fm.descent) * unit,
                                layout->format.reading,
                                layout->format.flow,
                                locale,
                                layout->mode};
          hr = IDWriteTextRenderer_DrawUnderline(renderer, ctx, x, y, &u, effect);
        }
        if (SUCCEEDED(hr) && strike) {
          DWRITE_STRIKETHROUGH s = {width,
                                    fm.strikethroughThickness * unit,
                                    -fm.strikethroughPosition * unit,
                                    layout->format.reading,
                                    layout->format.flow,
                                    locale,
                                    layout->mode};
          hr = IDWriteTextRenderer_DrawStrikethrough(renderer, ctx, x, y, &s, effect);
        }
      }
      if (effect) {
        IUnknown_Release(effect);
      }
      free(locale);
    }
  }
  free(ids);
  free(map);
  free(advances);
  free(offsets);
  IDWriteFontFace_Release(face);
  *index = stop;
  return hr;
}

D2D_API HRESULT dl_Draw(IDWriteTextLayout *self, void *ctx,
                        IDWriteTextRenderer *renderer, FLOAT x, FLOAT y) {
  if (!renderer) {
    return E_INVALIDARG;
  }
  BOOL disabled = FALSE;
  HRESULT hr = IDWriteTextRenderer_IsPixelSnappingDisabled(renderer, ctx, &disabled);
  if (FAILED(hr)) {
    return hr;
  }
  FLOAT scale = 0, translation = 0;
  if (!disabled) {
    DWRITE_MATRIX m;
    FLOAT dpi;
    hr = IDWriteTextRenderer_GetCurrentTransform(renderer, ctx, &m);
    if (FAILED(hr)) {
      return hr;
    }
    hr = IDWriteTextRenderer_GetPixelsPerDip(renderer, ctx, &dpi);
    if (FAILED(hr)) {
      return hr;
    }
    if (m.m12 == 0 && m.m21 == 0) {
      scale = m.m22 * dpi;
      translation = m.dy * dpi;
    } else if (m.m11 == 0 && m.m22 == 0) {
      scale = m.m21 * dpi;
      translation = m.dx * dpi;
    }
  }
  DwGeometry g;
  hr = dl_geometry(self, &g);
  if (FAILED(hr)) {
    return hr;
  }
  for (UINT32 j = 0; j < g.metrics.lineCount && SUCCEEDED(hr); j++) {
    DwRow *row = &g.rows[j];
    FLOAT baseline = y + row->top + row->metric.baseline;
    if (scale != 0) {
      baseline = (floorf(baseline * scale + translation + .5f) - translation) / scale;
    }
    for (UINT32 i = row->first; i < row->end && SUCCEEDED(hr);) {
      DwCell *cell = &g.cells[i];
      FLOAT origin = x + cell->hit.left + (cell->hit.bidiLevel ? cell->hit.width : 0);
      if (cell->object) {
        IUnknown *effect = dl_get(self, DL_EFFECT, cell->hit.textPosition, NULL).object;
        hr = IDWriteTextRenderer_DrawInlineObject(renderer, ctx, origin,
                                                  baseline - cell->ascent, cell->object,
                                                  FALSE, cell->hit.bidiLevel, effect);
        i++;
      } else if (cell->metric.isNewline) {
        i++;
      } else {
        hr = dl_draw_run(self, ctx, renderer, g.cells, &i, row->end, origin, baseline);
      }
    }
  }
  dl_free_geometry(&g);
  return hr;
}

D2D_API HRESULT dl_GetOverhangMetrics(IDWriteTextLayout *self,
                                      DWRITE_OVERHANG_METRICS *out) {
  if (!out) {
    return E_POINTER;
  }
  DwGeometry g;
  HRESULT hr = dl_geometry(self, &g);
  if (FAILED(hr)) {
    return hr;
  }
  *out = (DWRITE_OVERHANG_METRICS){0};
  BOOL any = FALSE;
  for (UINT32 j = 0; j < g.metrics.lineCount; j++) {
    DwRow *row = &g.rows[j];
    FLOAT baseline = row->top + row->metric.baseline;
    for (UINT32 i = row->first; i < row->end; i++) {
      DwCell *cell = &g.cells[i];
      DWRITE_OVERHANG_METRICS ink = cell->ink;
      if (cell->object) {
        DWRITE_OVERHANG_METRICS o = {0};
        IDWriteInlineObject_GetOverhangMetrics(cell->object, &o);
        ink = (DWRITE_OVERHANG_METRICS){-o.left, -cell->ascent - o.top,
                                        cell->metric.width + o.right,
                                        cell->descent + o.bottom};
      }
      if (ink.right <= ink.left || ink.bottom <= ink.top) {
        continue;
      }
      FLOAT left = -(cell->hit.left + ink.left),
            right = cell->hit.left + ink.right - g.metrics.layoutWidth,
            top = -(baseline + ink.top),
            bottom = baseline + ink.bottom - g.metrics.layoutHeight;
      if (!any || left > out->left) {
        out->left = left;
      }
      if (!any || right > out->right) {
        out->right = right;
      }
      if (!any || top > out->top) {
        out->top = top;
      }
      if (!any || bottom > out->bottom) {
        out->bottom = bottom;
      }
      any = TRUE;
    }
  }
  dl_free_geometry(&g);
  return S_OK;
}

D2D_API HRESULT dl_base_QueryInterface(IDWriteTextLayout *self, REFIID a, void **b) {
  return dw_format_query((IDWriteTextFormat *)self, a, b);
}

D2D_API ULONG dl_base_AddRef(IDWriteTextLayout *self) {
  return dw_format_add_ref((IDWriteTextFormat *)self);
}

D2D_API ULONG dl_base_Release(IDWriteTextLayout *self) {
  return dw_format_release((IDWriteTextFormat *)self);
}

D2D_API HRESULT dl_base_SetTextAlignment(IDWriteTextLayout *self,
                                         DWRITE_TEXT_ALIGNMENT a) {
  return dw_set_alignment((IDWriteTextFormat *)self, a);
}

D2D_API HRESULT dl_base_SetParagraphAlignment(IDWriteTextLayout *self,
                                              DWRITE_PARAGRAPH_ALIGNMENT a) {
  return dw_set_paragraph((IDWriteTextFormat *)self, a);
}

D2D_API HRESULT dl_base_SetWordWrapping(IDWriteTextLayout *self,
                                        DWRITE_WORD_WRAPPING a) {
  return dw_set_wrapping((IDWriteTextFormat *)self, a);
}

D2D_API HRESULT dl_base_SetReadingDirection(IDWriteTextLayout *self,
                                            DWRITE_READING_DIRECTION a) {
  return dw_set_reading((IDWriteTextFormat *)self, a);
}

D2D_API HRESULT dl_base_SetFlowDirection(IDWriteTextLayout *self,
                                         DWRITE_FLOW_DIRECTION a) {
  return dw_set_flow((IDWriteTextFormat *)self, a);
}

D2D_API HRESULT dl_base_SetIncrementalTabStop(IDWriteTextLayout *self, FLOAT a) {
  return dw_set_tab((IDWriteTextFormat *)self, a);
}

D2D_API HRESULT dl_base_SetLineSpacing(IDWriteTextLayout *self,
                                       DWRITE_LINE_SPACING_METHOD a, FLOAT b, FLOAT c) {
  return dw_set_spacing((IDWriteTextFormat *)self, a, b, c);
}

D2D_API DWRITE_TEXT_ALIGNMENT dl_base_GetTextAlignment(IDWriteTextLayout *self) {
  return dw_get_alignment((IDWriteTextFormat *)self);
}

D2D_API DWRITE_PARAGRAPH_ALIGNMENT
dl_base_GetParagraphAlignment(IDWriteTextLayout *self) {
  return dw_get_paragraph((IDWriteTextFormat *)self);
}

D2D_API DWRITE_WORD_WRAPPING dl_base_GetWordWrapping(IDWriteTextLayout *self) {
  return dw_get_wrapping((IDWriteTextFormat *)self);
}

D2D_API DWRITE_READING_DIRECTION dl_base_GetReadingDirection(IDWriteTextLayout *self) {
  return dw_get_reading((IDWriteTextFormat *)self);
}

D2D_API DWRITE_FLOW_DIRECTION dl_base_GetFlowDirection(IDWriteTextLayout *self) {
  return dw_get_flow((IDWriteTextFormat *)self);
}

D2D_API FLOAT dl_base_GetIncrementalTabStop(IDWriteTextLayout *self) {
  return dw_get_tab((IDWriteTextFormat *)self);
}

D2D_API HRESULT dl_base_GetLineSpacing(IDWriteTextLayout *self,
                                       DWRITE_LINE_SPACING_METHOD *a, FLOAT *b,
                                       FLOAT *c) {
  return dw_get_spacing((IDWriteTextFormat *)self, a, b, c);
}

D2D_API UINT32 dl_base_GetFontFamilyNameLength(IDWriteTextLayout *self) {
  return dw_family_length((IDWriteTextFormat *)self);
}

D2D_API HRESULT dl_base_GetFontFamilyName(IDWriteTextLayout *self, WCHAR *a, UINT32 b) {
  return dw_family((IDWriteTextFormat *)self, a, b);
}

D2D_API DWRITE_FONT_WEIGHT dl_base_GetFontWeight(IDWriteTextLayout *self) {
  return dw_weight((IDWriteTextFormat *)self);
}

D2D_API DWRITE_FONT_STYLE dl_base_GetFontStyle(IDWriteTextLayout *self) {
  return dw_style((IDWriteTextFormat *)self);
}

D2D_API DWRITE_FONT_STRETCH dl_base_GetFontStretch(IDWriteTextLayout *self) {
  return dw_stretch((IDWriteTextFormat *)self);
}

D2D_API FLOAT dl_base_GetFontSize(IDWriteTextLayout *self) {
  return dw_size((IDWriteTextFormat *)self);
}

D2D_API UINT32 dl_base_GetLocaleNameLength(IDWriteTextLayout *self) {
  return dw_locale_length((IDWriteTextFormat *)self);
}

D2D_API HRESULT dl_base_GetLocaleName(IDWriteTextLayout *self, WCHAR *a, UINT32 b) {
  return dw_locale((IDWriteTextFormat *)self, a, b);
}

D2D_API HRESULT dl_base_SetTrimming(IDWriteTextLayout *self, const DWRITE_TRIMMING *a,
                                    IDWriteInlineObject *b) {
  return dw_set_trimming((IDWriteTextFormat *)self, a, b);
}

D2D_API HRESULT dl_base_GetTrimming(IDWriteTextLayout *self, DWRITE_TRIMMING *a,
                                    IDWriteInlineObject **b) {
  return dw_get_trimming((IDWriteTextFormat *)self, a, b);
}

D2D_API HRESULT dl_base_GetFontCollection(IDWriteTextLayout *self,
                                          IDWriteFontCollection **a) {
  return dw_format_collection((IDWriteTextFormat *)self, a);
}

typedef struct IDWriteTextLayoutVtbl {
  HRESULT (*QueryInterface)(IDWriteTextLayout *, REFIID, void **);
  ULONG (*AddRef)(IDWriteTextLayout *);
  ULONG (*Release)(IDWriteTextLayout *);
  HRESULT (*SetTextAlignment)(IDWriteTextLayout *, DWRITE_TEXT_ALIGNMENT);
  HRESULT (*SetParagraphAlignment)(IDWriteTextLayout *, DWRITE_PARAGRAPH_ALIGNMENT);
  HRESULT (*SetWordWrapping)(IDWriteTextLayout *, DWRITE_WORD_WRAPPING);
  HRESULT (*SetReadingDirection)(IDWriteTextLayout *, DWRITE_READING_DIRECTION);
  HRESULT (*SetFlowDirection)(IDWriteTextLayout *, DWRITE_FLOW_DIRECTION);
  HRESULT (*SetIncrementalTabStop)(IDWriteTextLayout *, FLOAT);
  HRESULT (*SetLineSpacing)(IDWriteTextLayout *, DWRITE_LINE_SPACING_METHOD, FLOAT,
                            FLOAT);
  DWRITE_TEXT_ALIGNMENT (*GetTextAlignment)(IDWriteTextLayout *);
  DWRITE_PARAGRAPH_ALIGNMENT (*GetParagraphAlignment)(IDWriteTextLayout *);
  DWRITE_WORD_WRAPPING (*GetWordWrapping)(IDWriteTextLayout *);
  DWRITE_READING_DIRECTION (*GetReadingDirection)(IDWriteTextLayout *);
  DWRITE_FLOW_DIRECTION (*GetFlowDirection)(IDWriteTextLayout *);
  FLOAT (*GetIncrementalTabStop)(IDWriteTextLayout *);
  HRESULT (*GetLineSpacing)(IDWriteTextLayout *, DWRITE_LINE_SPACING_METHOD *, FLOAT *,
                            FLOAT *);
  UINT32 (*GetFontFamilyNameLength)(IDWriteTextLayout *);
  HRESULT (*GetFontFamilyName)(IDWriteTextLayout *, WCHAR *, UINT32);
  DWRITE_FONT_WEIGHT (*GetFontWeight)(IDWriteTextLayout *);
  DWRITE_FONT_STYLE (*GetFontStyle)(IDWriteTextLayout *);
  DWRITE_FONT_STRETCH (*GetFontStretch)(IDWriteTextLayout *);
  FLOAT (*GetFontSize)(IDWriteTextLayout *);
  UINT32 (*GetLocaleNameLength)(IDWriteTextLayout *);
  HRESULT (*GetLocaleName)(IDWriteTextLayout *, WCHAR *, UINT32);
  HRESULT (*SetTrimming)(IDWriteTextLayout *, const DWRITE_TRIMMING *,
                         IDWriteInlineObject *);
  HRESULT (*GetTrimming)(IDWriteTextLayout *, DWRITE_TRIMMING *,
                         IDWriteInlineObject **);
  HRESULT (*GetFontCollection)(IDWriteTextLayout *, IDWriteFontCollection **);
  HRESULT (*SetMaxWidth)(IDWriteTextLayout *, FLOAT);
  HRESULT (*SetMaxHeight)(IDWriteTextLayout *, FLOAT);
  HRESULT (*SetFontCollection)(IDWriteTextLayout *, IDWriteFontCollection *,
                               DWRITE_TEXT_RANGE);
  HRESULT (*SetFontFamilyName)(IDWriteTextLayout *, const WCHAR *, DWRITE_TEXT_RANGE);
  HRESULT (*SetFontWeight)(IDWriteTextLayout *, DWRITE_FONT_WEIGHT, DWRITE_TEXT_RANGE);
  HRESULT (*SetFontStyle)(IDWriteTextLayout *, DWRITE_FONT_STYLE, DWRITE_TEXT_RANGE);
  HRESULT (*SetFontStretch)(IDWriteTextLayout *, DWRITE_FONT_STRETCH,
                            DWRITE_TEXT_RANGE);
  HRESULT (*SetFontSize)(IDWriteTextLayout *, FLOAT, DWRITE_TEXT_RANGE);
  HRESULT (*SetUnderline)(IDWriteTextLayout *, BOOL, DWRITE_TEXT_RANGE);
  HRESULT (*SetStrikethrough)(IDWriteTextLayout *, BOOL, DWRITE_TEXT_RANGE);
  HRESULT (*SetDrawingEffect)(IDWriteTextLayout *, IUnknown *, DWRITE_TEXT_RANGE);
  HRESULT (*SetInlineObject)(IDWriteTextLayout *, IDWriteInlineObject *,
                             DWRITE_TEXT_RANGE);
  HRESULT (*SetTypography)(IDWriteTextLayout *, IDWriteTypography *, DWRITE_TEXT_RANGE);
  HRESULT (*SetLocaleName)(IDWriteTextLayout *, const WCHAR *, DWRITE_TEXT_RANGE);
  FLOAT (*GetMaxWidth)(IDWriteTextLayout *);
  FLOAT (*GetMaxHeight)(IDWriteTextLayout *);
  HRESULT (*IDWriteTextLayout_GetFontCollection)(IDWriteTextLayout *, UINT32,
                                                 IDWriteFontCollection **,
                                                 DWRITE_TEXT_RANGE *);
  HRESULT (*IDWriteTextLayout_GetFontFamilyNameLength)(IDWriteTextLayout *, UINT32,
                                                       UINT32 *, DWRITE_TEXT_RANGE *);
  HRESULT (*IDWriteTextLayout_GetFontFamilyName)(IDWriteTextLayout *, UINT32, WCHAR *,
                                                 UINT32, DWRITE_TEXT_RANGE *);
  HRESULT (*IDWriteTextLayout_GetFontWeight)(IDWriteTextLayout *, UINT32,
                                             DWRITE_FONT_WEIGHT *, DWRITE_TEXT_RANGE *);
  HRESULT (*IDWriteTextLayout_GetFontStyle)(IDWriteTextLayout *, UINT32,
                                            DWRITE_FONT_STYLE *, DWRITE_TEXT_RANGE *);
  HRESULT (*IDWriteTextLayout_GetFontStretch)(IDWriteTextLayout *, UINT32,
                                              DWRITE_FONT_STRETCH *,
                                              DWRITE_TEXT_RANGE *);
  HRESULT (*IDWriteTextLayout_GetFontSize)(IDWriteTextLayout *, UINT32, FLOAT *,
                                           DWRITE_TEXT_RANGE *);
  HRESULT (*GetUnderline)(IDWriteTextLayout *, UINT32, BOOL *, DWRITE_TEXT_RANGE *);
  HRESULT (*GetStrikethrough)(IDWriteTextLayout *, UINT32, BOOL *, DWRITE_TEXT_RANGE *);
  HRESULT (*GetDrawingEffect)(IDWriteTextLayout *, UINT32, IUnknown **,
                              DWRITE_TEXT_RANGE *);
  HRESULT (*GetInlineObject)(IDWriteTextLayout *, UINT32, IDWriteInlineObject **,
                             DWRITE_TEXT_RANGE *);
  HRESULT (*GetTypography)(IDWriteTextLayout *, UINT32, IDWriteTypography **,
                           DWRITE_TEXT_RANGE *);
  HRESULT (*IDWriteTextLayout_GetLocaleNameLength)(IDWriteTextLayout *, UINT32,
                                                   UINT32 *, DWRITE_TEXT_RANGE *);
  HRESULT (*IDWriteTextLayout_GetLocaleName)(IDWriteTextLayout *, UINT32, WCHAR *,
                                             UINT32, DWRITE_TEXT_RANGE *);
  HRESULT (*Draw)(IDWriteTextLayout *, void *, IDWriteTextRenderer *, FLOAT, FLOAT);
  HRESULT (*GetLineMetrics)(IDWriteTextLayout *, DWRITE_LINE_METRICS *, UINT32,
                            UINT32 *);
  HRESULT (*GetMetrics)(IDWriteTextLayout *, DWRITE_TEXT_METRICS *);
  HRESULT (*GetOverhangMetrics)(IDWriteTextLayout *, DWRITE_OVERHANG_METRICS *);
  HRESULT (*GetClusterMetrics)(IDWriteTextLayout *, DWRITE_CLUSTER_METRICS *, UINT32,
                               UINT32 *);
  HRESULT (*DetermineMinWidth)(IDWriteTextLayout *, FLOAT *);
  HRESULT (*HitTestPoint)(IDWriteTextLayout *, FLOAT, FLOAT, BOOL *, BOOL *,
                          DWRITE_HIT_TEST_METRICS *);
  HRESULT (*HitTestTextPosition)(IDWriteTextLayout *, UINT32, BOOL, FLOAT *, FLOAT *,
                                 DWRITE_HIT_TEST_METRICS *);
  HRESULT (*HitTestTextRange)(IDWriteTextLayout *, UINT32, UINT32, FLOAT, FLOAT,
                              DWRITE_HIT_TEST_METRICS *, UINT32, UINT32 *);
} IDWriteTextLayoutVtbl;

static const IDWriteTextLayoutVtbl dl_methods = {dl_base_QueryInterface,
                                                 dl_base_AddRef,
                                                 dl_base_Release,
                                                 dl_base_SetTextAlignment,
                                                 dl_base_SetParagraphAlignment,
                                                 dl_base_SetWordWrapping,
                                                 dl_base_SetReadingDirection,
                                                 dl_base_SetFlowDirection,
                                                 dl_base_SetIncrementalTabStop,
                                                 dl_base_SetLineSpacing,
                                                 dl_base_GetTextAlignment,
                                                 dl_base_GetParagraphAlignment,
                                                 dl_base_GetWordWrapping,
                                                 dl_base_GetReadingDirection,
                                                 dl_base_GetFlowDirection,
                                                 dl_base_GetIncrementalTabStop,
                                                 dl_base_GetLineSpacing,
                                                 dl_base_GetFontFamilyNameLength,
                                                 dl_base_GetFontFamilyName,
                                                 dl_base_GetFontWeight,
                                                 dl_base_GetFontStyle,
                                                 dl_base_GetFontStretch,
                                                 dl_base_GetFontSize,
                                                 dl_base_GetLocaleNameLength,
                                                 dl_base_GetLocaleName,
                                                 dl_base_SetTrimming,
                                                 dl_base_GetTrimming,
                                                 dl_base_GetFontCollection,
                                                 dl_SetMaxWidth,
                                                 dl_SetMaxHeight,
                                                 dl_SetFontCollection,
                                                 dl_SetFontFamilyName,
                                                 dl_SetFontWeight,
                                                 dl_SetFontStyle,
                                                 dl_SetFontStretch,
                                                 dl_SetFontSize,
                                                 dl_SetUnderline,
                                                 dl_SetStrikethrough,
                                                 dl_SetDrawingEffect,
                                                 dl_SetInlineObject,
                                                 dl_SetTypography,
                                                 dl_SetLocaleName,
                                                 dl_GetMaxWidth,
                                                 dl_GetMaxHeight,
                                                 dl_GetFontCollection,
                                                 dl_GetFontFamilyNameLength,
                                                 dl_GetFontFamilyName,
                                                 dl_GetFontWeight,
                                                 dl_GetFontStyle,
                                                 dl_GetFontStretch,
                                                 dl_GetFontSize,
                                                 dl_GetUnderline,
                                                 dl_GetStrikethrough,
                                                 dl_GetDrawingEffect,
                                                 dl_GetInlineObject,
                                                 dl_GetTypography,
                                                 dl_GetLocaleNameLength,
                                                 dl_GetLocaleName,
                                                 dl_Draw,
                                                 dl_GetLineMetrics,
                                                 dl_GetMetrics,
                                                 dl_GetOverhangMetrics,
                                                 dl_GetClusterMetrics,
                                                 dl_DetermineMinWidth,
                                                 dl_HitTestPoint,
                                                 dl_HitTestTextPosition,
                                                 dl_HitTestTextRange};
#define IDWriteTextLayout_QueryInterface(self, a, b)                                   \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define IDWriteTextLayout_AddRef(self) (self)->lpVtbl->AddRef(self)
#define IDWriteTextLayout_Release(self) (self)->lpVtbl->Release(self)
#define IDWriteTextLayout_SetTextAlignment(self, a)                                    \
  (self)->lpVtbl->SetTextAlignment(self, a)
#define IDWriteTextLayout_SetParagraphAlignment(self, a)                               \
  (self)->lpVtbl->SetParagraphAlignment(self, a)
#define IDWriteTextLayout_SetWordWrapping(self, a)                                     \
  (self)->lpVtbl->SetWordWrapping(self, a)
#define IDWriteTextLayout_SetReadingDirection(self, a)                                 \
  (self)->lpVtbl->SetReadingDirection(self, a)
#define IDWriteTextLayout_SetFlowDirection(self, a)                                    \
  (self)->lpVtbl->SetFlowDirection(self, a)
#define IDWriteTextLayout_SetIncrementalTabStop(self, a)                               \
  (self)->lpVtbl->SetIncrementalTabStop(self, a)
#define IDWriteTextLayout_SetLineSpacing(self, a, b, c)                                \
  (self)->lpVtbl->SetLineSpacing(self, a, b, c)
#define IDWriteTextLayout_GetTextAlignment(self) (self)->lpVtbl->GetTextAlignment(self)
#define IDWriteTextLayout_GetParagraphAlignment(self)                                  \
  (self)->lpVtbl->GetParagraphAlignment(self)
#define IDWriteTextLayout_GetWordWrapping(self) (self)->lpVtbl->GetWordWrapping(self)
#define IDWriteTextLayout_GetReadingDirection(self)                                    \
  (self)->lpVtbl->GetReadingDirection(self)
#define IDWriteTextLayout_GetFlowDirection(self) (self)->lpVtbl->GetFlowDirection(self)
#define IDWriteTextLayout_GetIncrementalTabStop(self)                                  \
  (self)->lpVtbl->GetIncrementalTabStop(self)
#define IDWriteTextLayout_GetLineSpacing(self, a, b, c)                                \
  (self)->lpVtbl->GetLineSpacing(self, a, b, c)
#define IDWriteTextLayout_SetTrimming(self, a, b)                                      \
  (self)->lpVtbl->SetTrimming(self, a, b)
#define IDWriteTextLayout_GetTrimming(self, a, b)                                      \
  (self)->lpVtbl->GetTrimming(self, a, b)
#define IDWriteTextLayout_SetMaxWidth(self, a) (self)->lpVtbl->SetMaxWidth(self, a)
#define IDWriteTextLayout_SetMaxHeight(self, a) (self)->lpVtbl->SetMaxHeight(self, a)
#define IDWriteTextLayout_SetFontCollection(self, a, b)                                \
  (self)->lpVtbl->SetFontCollection(self, a, b)
#define IDWriteTextLayout_SetFontFamilyName(self, a, b)                                \
  (self)->lpVtbl->SetFontFamilyName(self, a, b)
#define IDWriteTextLayout_SetFontWeight(self, a, b)                                    \
  (self)->lpVtbl->SetFontWeight(self, a, b)
#define IDWriteTextLayout_SetFontStyle(self, a, b)                                     \
  (self)->lpVtbl->SetFontStyle(self, a, b)
#define IDWriteTextLayout_SetFontStretch(self, a, b)                                   \
  (self)->lpVtbl->SetFontStretch(self, a, b)
#define IDWriteTextLayout_SetFontSize(self, a, b)                                      \
  (self)->lpVtbl->SetFontSize(self, a, b)
#define IDWriteTextLayout_SetUnderline(self, a, b)                                     \
  (self)->lpVtbl->SetUnderline(self, a, b)
#define IDWriteTextLayout_SetStrikethrough(self, a, b)                                 \
  (self)->lpVtbl->SetStrikethrough(self, a, b)
#define IDWriteTextLayout_SetDrawingEffect(self, a, b)                                 \
  (self)->lpVtbl->SetDrawingEffect(self, a, b)
#define IDWriteTextLayout_SetInlineObject(self, a, b)                                  \
  (self)->lpVtbl->SetInlineObject(self, a, b)
#define IDWriteTextLayout_SetTypography(self, a, b)                                    \
  (self)->lpVtbl->SetTypography(self, a, b)
#define IDWriteTextLayout_SetLocaleName(self, a, b)                                    \
  (self)->lpVtbl->SetLocaleName(self, a, b)
#define IDWriteTextLayout_GetMaxWidth(self) (self)->lpVtbl->GetMaxWidth(self)
#define IDWriteTextLayout_GetMaxHeight(self) (self)->lpVtbl->GetMaxHeight(self)
#define IDWriteTextLayout_GetFontCollection(self, a, b, c)                             \
  (self)->lpVtbl->IDWriteTextLayout_GetFontCollection(self, a, b, c)
#define IDWriteTextLayout_GetFontFamilyNameLength(self, a, b, c)                       \
  (self)->lpVtbl->IDWriteTextLayout_GetFontFamilyNameLength(self, a, b, c)
#define IDWriteTextLayout_GetFontFamilyName(self, a, b, c, d)                          \
  (self)->lpVtbl->IDWriteTextLayout_GetFontFamilyName(self, a, b, c, d)
#define IDWriteTextLayout_GetFontWeight(self, a, b, c)                                 \
  (self)->lpVtbl->IDWriteTextLayout_GetFontWeight(self, a, b, c)
#define IDWriteTextLayout_GetFontStyle(self, a, b, c)                                  \
  (self)->lpVtbl->IDWriteTextLayout_GetFontStyle(self, a, b, c)
#define IDWriteTextLayout_GetFontStretch(self, a, b, c)                                \
  (self)->lpVtbl->IDWriteTextLayout_GetFontStretch(self, a, b, c)
#define IDWriteTextLayout_GetFontSize(self, a, b, c)                                   \
  (self)->lpVtbl->IDWriteTextLayout_GetFontSize(self, a, b, c)
#define IDWriteTextLayout_GetUnderline(self, a, b, c)                                  \
  (self)->lpVtbl->GetUnderline(self, a, b, c)
#define IDWriteTextLayout_GetStrikethrough(self, a, b, c)                              \
  (self)->lpVtbl->GetStrikethrough(self, a, b, c)
#define IDWriteTextLayout_GetDrawingEffect(self, a, b, c)                              \
  (self)->lpVtbl->GetDrawingEffect(self, a, b, c)
#define IDWriteTextLayout_GetInlineObject(self, a, b, c)                               \
  (self)->lpVtbl->GetInlineObject(self, a, b, c)
#define IDWriteTextLayout_GetTypography(self, a, b, c)                                 \
  (self)->lpVtbl->GetTypography(self, a, b, c)
#define IDWriteTextLayout_GetLocaleNameLength(self, a, b, c)                           \
  (self)->lpVtbl->IDWriteTextLayout_GetLocaleNameLength(self, a, b, c)
#define IDWriteTextLayout_GetLocaleName(self, a, b, c, d)                              \
  (self)->lpVtbl->IDWriteTextLayout_GetLocaleName(self, a, b, c, d)
#define IDWriteTextLayout_Draw(self, a, b, c, d) (self)->lpVtbl->Draw(self, a, b, c, d)
#define IDWriteTextLayout_GetLineMetrics(self, a, b, c)                                \
  (self)->lpVtbl->GetLineMetrics(self, a, b, c)
#define IDWriteTextLayout_GetMetrics(self, a) (self)->lpVtbl->GetMetrics(self, a)
#define IDWriteTextLayout_GetOverhangMetrics(self, a)                                  \
  (self)->lpVtbl->GetOverhangMetrics(self, a)
#define IDWriteTextLayout_GetClusterMetrics(self, a, b, c)                             \
  (self)->lpVtbl->GetClusterMetrics(self, a, b, c)
#define IDWriteTextLayout_DetermineMinWidth(self, a)                                   \
  (self)->lpVtbl->DetermineMinWidth(self, a)
#define IDWriteTextLayout_HitTestPoint(self, a, b, c, d, e)                            \
  (self)->lpVtbl->HitTestPoint(self, a, b, c, d, e)
#define IDWriteTextLayout_HitTestTextPosition(self, a, b, c, d, e)                     \
  (self)->lpVtbl->HitTestTextPosition(self, a, b, c, d, e)
#define IDWriteTextLayout_HitTestTextRange(self, a, b, c, d, e, f, g)                  \
  (self)->lpVtbl->HitTestTextRange(self, a, b, c, d, e, f, g)

D2D_API void dl_destroy(void *self) {
  DwLayout *l = self;
  for (int k = 0; k < DL_COUNT; k++) {
    DwSpan *s = &l->spans[k];
    while (s->next) {
      dl_remove_next(s, k);
    }
    dl_clear(k, s->value);
  }
  free(l->text);
  dw_format_destroy(self);
}

D2D_API HRESULT dw_create_layout(IDWriteFactory *factory, const WCHAR *text,
                                 UINT32 length, IDWriteTextFormat *format, FLOAT width,
                                 FLOAT height, IDWriteTextLayout **out) {
  (void)factory;
  static const IID *const ids[] = {&IID_IDWriteTextLayout, &IID_IDWriteTextFormat,
                                   NULL};
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!format || (!text && length) || !(width >= 0) || !(height >= 0)) {
    return E_INVALIDARG;
  }
  DwLayout *l = d2d_object(sizeof *l, &dl_methods, ids);
  if (!l) {
    return E_OUTOFMEMORY;
  }
  DwTextFormat *f = &l->format;
  D2dObject base = f->base;
  *f = *dw_format(format);
  f->base = base;
  f->base.destroy = dl_destroy;
  if (f->sign) {
    IUnknown_AddRef((IUnknown *)f->sign);
  }
  if (f->collection) {
    IUnknown_AddRef((IUnknown *)f->collection);
  }
  f->family = dw_wide_copy(f->family);
  f->locale = dw_wide_copy(f->locale);
  l->text = calloc(length ? length : 1, sizeof(WCHAR));
  if (!l->text || !f->family || !f->locale) {
    d2d_release(l);
    return E_OUTOFMEMORY;
  }
  if (length) {
    memcpy(l->text, text, (size_t)length * sizeof(WCHAR));
  }
  l->length = length;
  l->width = width;
  l->height = height;
  l->spans[DL_FAMILY].value.name = dw_wide_copy(f->family);
  l->spans[DL_LOCALE].value.name = dw_wide_copy(f->locale);
  if (!l->spans[DL_FAMILY].value.name || !l->spans[DL_LOCALE].value.name) {
    d2d_release(l);
    return E_OUTOFMEMORY;
  }
  l->spans[DL_WEIGHT].value.number = f->weight;
  l->spans[DL_STYLE].value.number = f->style;
  l->spans[DL_STRETCH].value.number = f->stretch;
  l->spans[DL_SIZE].value.size = f->size;
  l->spans[DL_COLLECTION].value.object = (IUnknown *)f->collection;
  if (f->collection) {
    IUnknown_AddRef((IUnknown *)f->collection);
  }
  *out = (IDWriteTextLayout *)l;
  return S_OK;
}

D2D_API HRESULT dw_create_gdi_layout(IDWriteFactory *factory, const WCHAR *text,
                                     UINT32 length, IDWriteTextFormat *format,
                                     FLOAT width, FLOAT height, FLOAT ppdip,
                                     const DWRITE_MATRIX *transform, BOOL natural,
                                     IDWriteTextLayout **out) {
  if (!(ppdip > 0)) {
    if (out) {
      *out = NULL;
    }
    return E_INVALIDARG;
  }
  HRESULT hr = dw_create_layout(factory, text, length, format, width, height, out);
  if (SUCCEEDED(hr)) {
    FLOAT scale = transform ? hypotf(transform->m11, transform->m12) : 1;
    ((DwLayout *)*out)->mode =
        natural ? DWRITE_MEASURING_MODE_GDI_NATURAL : DWRITE_MEASURING_MODE_GDI_CLASSIC;
    ((DwLayout *)*out)->scale = natural ? 0 : ppdip * scale;
  }
  return hr;
}

/* The sign owns a one-character layout, independent of subsequent format edits. */
typedef struct {
  D2dObject base;
  IDWriteTextLayout *layout;
} DwEllipsis;

D2D_API void dl_sign_destroy(void *self) {
  DwEllipsis *sign = self;
  if (sign->layout) {
    IDWriteTextLayout_Release(sign->layout);
  }
}

D2D_API HRESULT dl_sign_query(IDWriteInlineObject *s, REFIID id, void **out) {
  return d2d_query(s, id, out);
}

D2D_API ULONG dl_sign_add(IDWriteInlineObject *s) {
  return d2d_add_ref(s);
}

D2D_API ULONG dl_sign_release(IDWriteInlineObject *s) {
  return d2d_release(s);
}

D2D_API HRESULT dl_sign_draw(IDWriteInlineObject *s, void *ctx,
                             IDWriteTextRenderer *renderer, FLOAT x, FLOAT y,
                             BOOL sideways, BOOL rtl, IUnknown *effect) {
  if (sideways) {
    return E_NOTIMPL;
  }
  IDWriteTextLayout *l = ((DwEllipsis *)s)->layout;
  DWRITE_TEXT_RANGE r = {0, 1};
  HRESULT hr = dl_SetDrawingEffect(l, effect, r);
  if (FAILED(hr)) {
    return hr;
  }
  dl_base_SetReadingDirection(l, rtl ? DWRITE_READING_DIRECTION_RIGHT_TO_LEFT
                                     : DWRITE_READING_DIRECTION_LEFT_TO_RIGHT);
  hr = dl_Draw(l, ctx, renderer, x, y);
  dl_SetDrawingEffect(l, NULL, r);
  return hr;
}

D2D_API HRESULT dl_sign_metrics(IDWriteInlineObject *s,
                                DWRITE_INLINE_OBJECT_METRICS *out) {
  if (!out) {
    return E_POINTER;
  }
  DWRITE_TEXT_METRICS m;
  HRESULT hr = dl_GetMetrics(((DwEllipsis *)s)->layout, &m);
  if (SUCCEEDED(hr)) {
    *out = (DWRITE_INLINE_OBJECT_METRICS){m.width, 0, 0, FALSE};
  }
  return hr;
}

D2D_API HRESULT dl_sign_overhang(IDWriteInlineObject *s, DWRITE_OVERHANG_METRICS *out) {
  return dl_GetOverhangMetrics(((DwEllipsis *)s)->layout, out);
}

D2D_API HRESULT dl_sign_break(IDWriteInlineObject *s, DWRITE_BREAK_CONDITION *before,
                              DWRITE_BREAK_CONDITION *after) {
  (void)s;
  if (!before || !after) {
    return E_POINTER;
  }
  *before = *after = DWRITE_BREAK_CONDITION_NEUTRAL;
  return S_OK;
}

D2D_API HRESULT dw_create_ellipsis(IDWriteFactory *factory, IDWriteTextFormat *format,
                                   IDWriteInlineObject **out) {
  static const IDWriteInlineObjectVtbl methods = {
      dl_sign_query,   dl_sign_add,      dl_sign_release, dl_sign_draw,
      dl_sign_metrics, dl_sign_overhang, dl_sign_break};
  static const IID *const ids[] = {&IID_IDWriteInlineObject, NULL};
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!format) {
    return E_INVALIDARG;
  }
  DwEllipsis *s = d2d_object(sizeof *s, &methods, ids);
  if (!s) {
    return E_OUTOFMEMORY;
  }
  s->base.destroy = dl_sign_destroy;
  WCHAR ellipsis = 0x2026;
  HRESULT hr = dw_create_layout(factory, &ellipsis, 1, format, 0, 0, &s->layout);
  if (FAILED(hr)) {
    d2d_release(s);
    return hr;
  }
  DwTextFormat *f = &((DwLayout *)s->layout)->format;
  f->alignment = DWRITE_TEXT_ALIGNMENT_LEADING;
  f->paragraph = DWRITE_PARAGRAPH_ALIGNMENT_NEAR;
  f->wrapping = DWRITE_WORD_WRAPPING_NO_WRAP;
  *out = (IDWriteInlineObject *)s;
  return S_OK;
}
#endif
