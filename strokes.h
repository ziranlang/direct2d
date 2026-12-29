/* Immutable stroke properties. Dash lengths and offsets are in stroke widths. */
#ifndef ZIRAN_DIRECT2D_STROKES_H
#define ZIRAN_DIRECT2D_STROKES_H

typedef struct ID2D1StrokeStyleVtbl {
  D2D_RESOURCE_METHODS(ID2D1StrokeStyle)
  D2D1_CAP_STYLE (*GetStartCap)(ID2D1StrokeStyle *);
  D2D1_CAP_STYLE (*GetEndCap)(ID2D1StrokeStyle *);
  D2D1_CAP_STYLE (*GetDashCap)(ID2D1StrokeStyle *);
  FLOAT (*GetMiterLimit)(ID2D1StrokeStyle *);
  D2D1_LINE_JOIN (*GetLineJoin)(ID2D1StrokeStyle *);
  FLOAT (*GetDashOffset)(ID2D1StrokeStyle *);
  D2D1_DASH_STYLE (*GetDashStyle)(ID2D1StrokeStyle *);
  UINT32 (*GetDashesCount)(ID2D1StrokeStyle *);
  void (*GetDashes)(ID2D1StrokeStyle *, FLOAT *, UINT32);
} ID2D1StrokeStyleVtbl;

#define ID2D1StrokeStyle_QueryInterface(self, a, b)                                    \
  (self)->lpVtbl->QueryInterface(self, a, b)
#define ID2D1StrokeStyle_AddRef(self) (self)->lpVtbl->AddRef(self)
#define ID2D1StrokeStyle_Release(self) (self)->lpVtbl->Release(self)
#define ID2D1StrokeStyle_GetFactory(self, a) (self)->lpVtbl->GetFactory(self, a)
#define ID2D1StrokeStyle_GetStartCap(self) (self)->lpVtbl->GetStartCap(self)
#define ID2D1StrokeStyle_GetEndCap(self) (self)->lpVtbl->GetEndCap(self)
#define ID2D1StrokeStyle_GetDashCap(self) (self)->lpVtbl->GetDashCap(self)
#define ID2D1StrokeStyle_GetMiterLimit(self) (self)->lpVtbl->GetMiterLimit(self)
#define ID2D1StrokeStyle_GetLineJoin(self) (self)->lpVtbl->GetLineJoin(self)
#define ID2D1StrokeStyle_GetDashOffset(self) (self)->lpVtbl->GetDashOffset(self)
#define ID2D1StrokeStyle_GetDashStyle(self) (self)->lpVtbl->GetDashStyle(self)
#define ID2D1StrokeStyle_GetDashesCount(self) (self)->lpVtbl->GetDashesCount(self)
#define ID2D1StrokeStyle_GetDashes(self, a, b) (self)->lpVtbl->GetDashes(self, a, b)

#define ID2D1Factory_CreateStrokeStyle(f, p, d, n, out)                                \
  (f)->lpVtbl->CreateStrokeStyle(f, p, d, n, out)
#define ID2D1Factory_ReloadSystemMetrics(f) (f)->lpVtbl->ReloadSystemMetrics(f)

typedef struct {
  D2dResource resource;
  D2D1_STROKE_STYLE_PROPERTIES props;
  UINT32 count;
  FLOAT *pattern;
} D2dStyle;

D2D_API HRESULT d2d_style_query(ID2D1StrokeStyle *s, REFIID id, void **out) {
  return d2d_query(s, id, out);
}

D2D_API ULONG d2d_style_add(ID2D1StrokeStyle *s) {
  return d2d_add_ref(s);
}

D2D_API ULONG d2d_style_release(ID2D1StrokeStyle *s) {
  return d2d_release(s);
}

D2D_API void d2d_style_factory(ID2D1StrokeStyle *s, ID2D1Factory **out) {
  d2d_get_factory(s, out);
}

D2D_API D2D1_CAP_STYLE d2d_style_startCap(ID2D1StrokeStyle *s) {
  return ((D2dStyle *)s)->props.startCap;
}

D2D_API D2D1_CAP_STYLE d2d_style_endCap(ID2D1StrokeStyle *s) {
  return ((D2dStyle *)s)->props.endCap;
}

D2D_API D2D1_CAP_STYLE d2d_style_dashCap(ID2D1StrokeStyle *s) {
  return ((D2dStyle *)s)->props.dashCap;
}

D2D_API FLOAT d2d_style_miterLimit(ID2D1StrokeStyle *s) {
  return ((D2dStyle *)s)->props.miterLimit;
}

D2D_API D2D1_LINE_JOIN d2d_style_lineJoin(ID2D1StrokeStyle *s) {
  return ((D2dStyle *)s)->props.lineJoin;
}

D2D_API FLOAT d2d_style_dashOffset(ID2D1StrokeStyle *s) {
  return ((D2dStyle *)s)->props.dashOffset;
}

D2D_API D2D1_DASH_STYLE d2d_style_dashStyle(ID2D1StrokeStyle *s) {
  return ((D2dStyle *)s)->props.dashStyle;
}

D2D_API UINT32 d2d_style_count(ID2D1StrokeStyle *s) {
  return ((D2dStyle *)s)->count;
}

D2D_API void d2d_style_copy(ID2D1StrokeStyle *self, FLOAT *out, UINT32 n) {
  D2dStyle *s = (D2dStyle *)self;
  for (UINT32 i = 0; i < n; ++i) {
    out[i] = i < s->count ? s->pattern[i] : 0;
  }
}

static const ID2D1StrokeStyleVtbl d2d_style_methods = {
    d2d_style_query,    d2d_style_add,        d2d_style_release,   d2d_style_factory,
    d2d_style_startCap, d2d_style_endCap,     d2d_style_dashCap,   d2d_style_miterLimit,
    d2d_style_lineJoin, d2d_style_dashOffset, d2d_style_dashStyle, d2d_style_count,
    d2d_style_copy};
static const IID *const d2d_style_iids[] = {&IID_ID2D1Resource, &IID_ID2D1StrokeStyle,
                                            NULL};

D2D_API HRESULT d2d_create_style(ID2D1Factory *f, const D2D1_STROKE_STYLE_PROPERTIES *p,
                                 const FLOAT *pattern, UINT32 count,
                                 ID2D1StrokeStyle **out) {
  static const FLOAT dash[] = {2, 2, 0, 2, 0, 2};
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!p || (unsigned)p->dashStyle > D2D1_DASH_STYLE_CUSTOM) {
    return E_INVALIDARG;
  }
  if (p->dashStyle == D2D1_DASH_STYLE_CUSTOM) {
    if (!count || !pattern) {
      return E_INVALIDARG;
    }
  } else {
    if (count) {
      return E_INVALIDARG;
    }
    pattern = dash;
    switch (p->dashStyle) {
    case D2D1_DASH_STYLE_DOT:
      pattern = dash + 2;
      count = 2;
      break;
    case D2D1_DASH_STYLE_DASH:
      count = 2;
      break;
    case D2D1_DASH_STYLE_DASH_DOT:
      count = 4;
      break;
    case D2D1_DASH_STYLE_DASH_DOT_DOT:
      count = 6;
      break;
    default:
      break;
    }
  }
  if (count > (0xffffffffu - sizeof(D2dStyle)) / sizeof(FLOAT)) {
    return E_OUTOFMEMORY;
  }
  D2dStyle *s = (D2dStyle *)d2d_object(sizeof(D2dStyle) + count * sizeof(FLOAT),
                                       &d2d_style_methods, d2d_style_iids);
  if (!s) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&s->resource, f);
  s->props = *p;
  s->count = count;
  s->pattern = (FLOAT *)(s + 1);
  if (count) {
    memcpy(s->pattern, pattern, count * sizeof(FLOAT));
  }
  *out = (ID2D1StrokeStyle *)s;
  return S_OK;
}
#endif
