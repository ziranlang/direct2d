/* Bridge DirectWrite layout callbacks to the current WIC drawing session. */
#ifndef ZIRAN_DIRECT2D_DRAWTEXT_H
#define ZIRAN_DIRECT2D_DRAWTEXT_H

D2D_API DWRITE_MATRIX dt_matrix(D2D1_MATRIX_3X2_F m) {
  return (DWRITE_MATRIX){m._11, m._12, m._21, m._22, m._31, m._32};
}

D2D_API void d2d_text_glyph(ID2D1RenderTarget *self, D2D1_POINT_2F point,
                            const DWRITE_GLYPH_RUN *run, ID2D1Brush *brush,
                            DWRITE_MEASURING_MODE measure) {
  D2dTarget *t = d2d_target(self);
  if (!t->drawing) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
    return;
  }
  D2D1_MATRIX_3X2_F m = d2d_device_matrix(t);
  DWRITE_MATRIX matrix = dt_matrix(m);
  D2dPaint paint = {0};
  if (!brush || !d2d_prepare_paint(&paint, brush, &m)) {
    return;
  }
  int aliased = t->state.textAntialiasMode == D2D1_TEXT_ANTIALIAS_MODE_ALIASED;
  IDWriteGlyphRunAnalysis *a = NULL;
  HRESULT hr = dw_create_alpha(NULL, run, 1, &matrix,
                               aliased ? DWRITE_RENDERING_MODE_ALIASED
                                       : DWRITE_RENDERING_MODE_NATURAL,
                               measure, point.x, point.y, &a);
  if (FAILED(hr)) {
    d2d_target_error(t, hr);
    return;
  }
  DwAlpha *mask = (DwAlpha *)a;
  RECT b = mask->bounds;
  D2dSurface s = t->surface;
  for (int y = b.top < 0 ? 0 : b.top; y < b.bottom && y < s.height; ++y) {
    for (int x = b.left < 0 ? 0 : b.left; x < b.right && x < s.width; ++x) {
      int i = (y - b.top) * (b.right - b.left) + x - b.left;
      BYTE *p = mask->pixels + (aliased ? i : 3 * i);
      double alpha = aliased ? p[0] / 255.0 : (p[0] + p[1] + p[2]) / 765.0;
      if (!alpha) {
        continue;
      }
      double sample[4];
      if (paint.brush) {
        d2d_sample_brush(&paint, x, y, sample);
      }
      d2d_blend(s.pixels + (size_t)y * s.stride + 4 * x,
                paint.brush ? sample : paint.solid,
                alpha * d2d_clip_coverage(&t->clip[t->clips], x, y, aliased));
    }
  }
  IDWriteGlyphRunAnalysis_Release(a);
}

typedef struct {
  ID2D1RenderTarget *target;
  ID2D1Brush *brush;
  D2D1_DRAW_TEXT_OPTIONS options;
} DtContext;

D2D_API HRESULT dt_snap(IDWriteTextRenderer *r, void *ctx, BOOL *out) {
  (void)r;
  *out = (((DtContext *)ctx)->options & D2D1_DRAW_TEXT_OPTIONS_NO_SNAP) != 0;
  return S_OK;
}

D2D_API HRESULT dt_transform(IDWriteTextRenderer *r, void *ctx, DWRITE_MATRIX *out) {
  (void)r;
  *out = dt_matrix(d2d_target(((DtContext *)ctx)->target)->state.transform);
  return S_OK;
}

D2D_API HRESULT dt_dpi(IDWriteTextRenderer *r, void *ctx, FLOAT *out) {
  (void)r;
  *out = d2d_target(((DtContext *)ctx)->target)->dpi_y / 96;
  return S_OK;
}

D2D_API HRESULT dt_glyph(IDWriteTextRenderer *r, void *ctx, FLOAT x, FLOAT y,
                         DWRITE_MEASURING_MODE mode, const DWRITE_GLYPH_RUN *run,
                         const DWRITE_GLYPH_RUN_DESCRIPTION *desc, IUnknown *effect) {
  (void)r;
  (void)desc;
  DtContext *c = (DtContext *)ctx;
  ID2D1Brush *brush = NULL;
  if (effect &&
      FAILED(IUnknown_QueryInterface(effect, &IID_ID2D1Brush, (void **)&brush))) {
    return E_NOINTERFACE;
  }
  d2d_text_glyph(c->target, (D2D1_POINT_2F){x, y}, run, brush ? brush : c->brush, mode);
  if (brush) {
    ID2D1Brush_Release(brush);
  }
  return d2d_target(c->target)->error;
}

D2D_API HRESULT dt_decoration(void *ctx, FLOAT x, FLOAT y, FLOAT w, FLOAT h,
                              IUnknown *effect) {
  DtContext *c = (DtContext *)ctx;
  D2D1_RECT_F rect = {x, y, x + w, y + h};
  ID2D1Brush *brush = NULL;
  if (effect &&
      FAILED(IUnknown_QueryInterface(effect, &IID_ID2D1Brush, (void **)&brush))) {
    return E_NOINTERFACE;
  }
  d2d_target_fill_rect(c->target, &rect, brush ? brush : c->brush);
  if (brush) {
    ID2D1Brush_Release(brush);
  }
  return d2d_target(c->target)->error;
}

D2D_API HRESULT dt_under(IDWriteTextRenderer *r, void *ctx, FLOAT x, FLOAT y,
                         const DWRITE_UNDERLINE *line, IUnknown *effect) {
  (void)r;
  return dt_decoration(ctx, x, y + line->offset, line->width, line->thickness, effect);
}

D2D_API HRESULT dt_strike(IDWriteTextRenderer *r, void *ctx, FLOAT x, FLOAT y,
                          const DWRITE_STRIKETHROUGH *line, IUnknown *effect) {
  (void)r;
  return dt_decoration(ctx, x, y + line->offset, line->width, line->thickness, effect);
}

D2D_API HRESULT dt_inline(IDWriteTextRenderer *r, void *ctx, FLOAT x, FLOAT y,
                          IDWriteInlineObject *obj, BOOL sideways, BOOL rtl,
                          IUnknown *effect) {
  return IDWriteInlineObject_Draw(obj, ctx, r, x, y, sideways, rtl, effect);
}
DW_OBJECT(IDWriteTextRenderer, dt_renderer)
static const IID *const dt_interfaces[] = {&IID_IDWriteTextRenderer,
                                           &IID_IDWritePixelSnapping, NULL};
static const IDWriteTextRendererVtbl dt_methods = {dt_renderer_query,
                                                   dt_renderer_add_ref,
                                                   dt_renderer_release,
                                                   dt_snap,
                                                   dt_transform,
                                                   dt_dpi,
                                                   dt_glyph,
                                                   dt_under,
                                                   dt_strike,
                                                   dt_inline};

D2D_API void d2d_text_layout(ID2D1RenderTarget *self, D2D1_POINT_2F point,
                             IDWriteTextLayout *layout, ID2D1Brush *brush,
                             D2D1_DRAW_TEXT_OPTIONS options) {
  D2dTarget *t = d2d_target(self);
  if (!layout || !brush) {
    d2d_target_error(t, E_INVALIDARG);
    return;
  }
  IDWriteTextRenderer *r =
      (IDWriteTextRenderer *)d2d_object(sizeof(D2dObject), &dt_methods, dt_interfaces);
  if (!r) {
    d2d_target_error(t, E_OUTOFMEMORY);
    return;
  }
  DtContext ctx = {self, brush, options};
  int clips = t->clips;
  if (options & D2D1_DRAW_TEXT_OPTIONS_CLIP) {
    D2D1_RECT_F rect = {point.x, point.y,
                        point.x + IDWriteTextLayout_GetMaxWidth(layout),
                        point.y + IDWriteTextLayout_GetMaxHeight(layout)};
    d2d_target_push_clip(self, &rect, D2D1_ANTIALIAS_MODE_ALIASED);
  }
  HRESULT hr = IDWriteTextLayout_Draw(layout, &ctx, r, point.x, point.y);
  if (t->clips > clips) {
    d2d_target_pop_clip(self);
  }
  IDWriteTextRenderer_Release(r);
  if (FAILED(hr)) {
    d2d_target_error(t, hr);
  }
}

D2D_API void d2d_text(ID2D1RenderTarget *self, const WCHAR *text, UINT32 n,
                      IDWriteTextFormat *fmt, const D2D1_RECT_F *box, ID2D1Brush *brush,
                      D2D1_DRAW_TEXT_OPTIONS options, DWRITE_MEASURING_MODE mode) {
  D2dTarget *t = d2d_target(self);
  if (!box) {
    d2d_target_error(t, E_INVALIDARG);
    return;
  }
  IDWriteTextLayout *layout = NULL;
  FLOAT w = box->right - box->left, h = box->bottom - box->top;
  HRESULT hr =
      mode == DWRITE_MEASURING_MODE_NATURAL
          ? dw_create_layout(NULL, text, n, fmt, w, h, &layout)
          : dw_create_gdi_layout(NULL, text, n, fmt, w, h, t->dpi_y / 96, NULL,
                                 mode == DWRITE_MEASURING_MODE_GDI_NATURAL, &layout);
  if (FAILED(hr)) {
    d2d_target_error(t, hr);
    return;
  }
  d2d_text_layout(self, (D2D1_POINT_2F){box->left, box->top}, layout, brush, options);
  IDWriteTextLayout_Release(layout);
}
#endif
