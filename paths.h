/* A sink owns its destination until released, even after Close. */
typedef struct {
  D2dObject base;
  D2dPath *path;
  D2D1_PATH_SEGMENT flags;
  int active, closed;
  HRESULT error;
} D2dWriter;

#define D2D_PATH_UNKNOWN(T)                                                            \
  (HRESULT(*)(T *, REFIID, void **)) d2d_query, (ULONG(*)(T *))d2d_add_ref,            \
      (ULONG(*)(T *))d2d_release

D2D_API void d2d_writer_destroy(void *s) {
  d2d_release(((D2dWriter *)s)->path);
}

D2D_API void d2d_record(ID2D1GeometrySink *s, D2dCommand cmd) {
  D2dWriter *w = (D2dWriter *)s;
  D2dPath *p = w->path;
  if (w->closed || FAILED(w->error)) {
    return;
  }
  if ((cmd.kind == D2D_MOVE) == w->active) {
    w->error = D2DERR_WRONG_STATE;
    return;
  }
  if (p->count == p->capacity) {
    size_t cap = p->capacity ? p->capacity * 2 : 16;
    if (cap > SIZE_MAX / sizeof cmd || cap > UINT32_MAX) {
      w->error = E_OUTOFMEMORY;
      return;
    }
    D2dCommand *a = realloc(p->cmd, cap * sizeof cmd);
    if (!a) {
      w->error = E_OUTOFMEMORY;
      return;
    }
    p->cmd = a;
    p->capacity = cap;
  }
  cmd.flags = w->flags;
  p->cmd[p->count++] = cmd;
  if (cmd.kind == D2D_MOVE) {
    w->active = 1;
    p->figures++;
  } else if (cmd.kind == D2D_END) {
    w->active = 0;
    p->segments += cmd.mode;
  } else {
    p->segments++;
  }
}

D2D_API void d2d_sink_mode(ID2D1GeometrySink *s, D2D1_FILL_MODE m) {
  D2dWriter *w = (D2dWriter *)s;
  if (w->closed) {
    return;
  }
  if (w->path->count) {
    w->error = D2DERR_WRONG_STATE;
  } else {
    w->path->mode = m;
  }
}

D2D_API void d2d_sink_flags(ID2D1GeometrySink *s, D2D1_PATH_SEGMENT flags) {
  ((D2dWriter *)s)->flags = flags;
}

D2D_API void d2d_begin_figure(ID2D1GeometrySink *s, D2D1_POINT_2F a,
                              D2D1_FIGURE_BEGIN b) {
  D2dCommand c = {0};
  c.kind = D2D_MOVE;
  c.point = a;
  c.mode = b;
  d2d_record(s, c);
}

D2D_API void d2d_end_figure(ID2D1GeometrySink *s, D2D1_FIGURE_END e) {
  D2dCommand c = {0};
  c.kind = D2D_END;
  c.mode = e;
  d2d_record(s, c);
}

D2D_API HRESULT d2d_sink_close(ID2D1GeometrySink *s) {
  D2dWriter *w = (D2dWriter *)s;
  if (w->closed) {
    return D2DERR_WRONG_STATE;
  }
  w->closed = 1;
  if (w->active && SUCCEEDED(w->error)) {
    w->error = D2DERR_WRONG_STATE;
  }
  w->path->state = FAILED(w->error) ? -1 : 2;
  return w->error;
}

D2D_API void d2d_add_line(ID2D1GeometrySink *s, D2D1_POINT_2F a) {
  D2dCommand c = {0};
  c.kind = D2D_LINE;
  c.point = a;
  d2d_record(s, c);
}

D2D_API void d2d_add_lines(ID2D1GeometrySink *s, const D2D1_POINT_2F *a, UINT32 n) {
  for (UINT32 i = 0; i < n; i++) {
    d2d_add_line(s, a[i]);
  }
}

D2D_API void d2d_add_cubic(ID2D1GeometrySink *s, const D2D1_BEZIER_SEGMENT *a) {
  D2dCommand c = {0};
  c.kind = D2D_CUBIC;
  c.cubic = *a;
  d2d_record(s, c);
}

D2D_API void d2d_add_cubics(ID2D1GeometrySink *s, const D2D1_BEZIER_SEGMENT *a,
                            UINT32 n) {
  for (UINT32 i = 0; i < n; i++) {
    d2d_add_cubic(s, &a[i]);
  }
}

D2D_API void d2d_add_quad(ID2D1GeometrySink *s,
                          const D2D1_QUADRATIC_BEZIER_SEGMENT *a) {
  D2dCommand c = {0};
  c.kind = D2D_QUAD;
  c.quad = *a;
  d2d_record(s, c);
}

D2D_API void d2d_add_quads(ID2D1GeometrySink *s, const D2D1_QUADRATIC_BEZIER_SEGMENT *a,
                           UINT32 n) {
  for (UINT32 i = 0; i < n; i++) {
    d2d_add_quad(s, &a[i]);
  }
}

D2D_API void d2d_add_arc(ID2D1GeometrySink *s, const D2D1_ARC_SEGMENT *a) {
  D2dCommand c = {0};
  c.kind = D2D_ARC;
  c.arc = *a;
  d2d_record(s, c);
}

static const ID2D1GeometrySinkVtbl d2d_writer_methods = {
    D2D_PATH_UNKNOWN(ID2D1GeometrySink),
    d2d_sink_mode,
    d2d_sink_flags,
    d2d_begin_figure,
    d2d_add_lines,
    d2d_add_cubics,
    d2d_end_figure,
    d2d_sink_close,
    d2d_add_line,
    d2d_add_cubic,
    d2d_add_quad,
    d2d_add_quads,
    d2d_add_arc};

D2D_API HRESULT d2d_path_open(ID2D1PathGeometry *self, ID2D1GeometrySink **out) {
  static const IID *const ids[] = {&IID_ID2D1GeometrySink,
                                   &IID_ID2D1SimplifiedGeometrySink, NULL};
  D2dPath *p = (D2dPath *)self;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (p->state) {
    return D2DERR_WRONG_STATE;
  }
  D2dWriter *w = d2d_object(sizeof *w, &d2d_writer_methods, ids);
  if (!w) {
    return E_OUTOFMEMORY;
  }
  w->base.destroy = d2d_writer_destroy;
  w->path = p;
  d2d_add_ref(p);
  p->state = 1;
  *out = (ID2D1GeometrySink *)w;
  return S_OK;
}

D2D_API HRESULT d2d_stream(ID2D1PathGeometry *self, ID2D1GeometrySink *s) {
  D2dPath *p = (D2dPath *)self;
  if (!s) {
    return E_POINTER;
  }
  if (p->state != 2) {
    return D2DERR_WRONG_STATE;
  }
  ID2D1GeometrySink_SetFillMode(s, p->mode);
  for (size_t i = 0; i < p->count; i++) {
    D2dCommand *c = p->cmd + i;
    ID2D1GeometrySink_SetSegmentFlags(s, c->flags);
    switch (c->kind) {
    case D2D_MOVE:
      ID2D1GeometrySink_BeginFigure(s, c->point, c->mode);
      break;
    case D2D_END:
      ID2D1GeometrySink_EndFigure(s, c->mode);
      break;
    case D2D_LINE:
      ID2D1GeometrySink_AddLine(s, c->point);
      break;
    case D2D_CUBIC:
      ID2D1GeometrySink_AddBezier(s, &c->cubic);
      break;
    case D2D_QUAD:
      ID2D1GeometrySink_AddQuadraticBezier(s, &c->quad);
      break;
    case D2D_ARC:
      ID2D1GeometrySink_AddArc(s, &c->arc);
      break;
    }
  }
  return S_OK;
}

D2D_API HRESULT d2d_segments(ID2D1PathGeometry *self, UINT32 *n) {
  D2dPath *p = (D2dPath *)self;
  if (!n) {
    return E_POINTER;
  }
  if (p->state != 2) {
    return D2DERR_WRONG_STATE;
  }
  *n = p->segments;
  return S_OK;
}

D2D_API HRESULT d2d_figures(ID2D1PathGeometry *self, UINT32 *n) {
  D2dPath *p = (D2dPath *)self;
  if (!n) {
    return E_POINTER;
  }
  if (p->state != 2) {
    return D2DERR_WRONG_STATE;
  }
  *n = p->figures;
  return S_OK;
}

D2D_API void d2d_path_destroy(void *self) {
  D2dPath *p = self;
  for (UINT32 i = 0; i < p->sources; i++) {
    d2d_release(p->items[i]);
  }
  free(p->items);
  free(p->cmd);
  d2d_resource_destroy(p);
}

D2D_API HRESULT d2d_create_path(ID2D1Factory *f, ID2D1PathGeometry **out) {
  static const ID2D1PathGeometryVtbl methods = {D2D_GEOMETRY_TABLE(ID2D1PathGeometry),
                                                d2d_path_open, d2d_stream, d2d_segments,
                                                d2d_figures};
  static const IID *const ids[] = {&IID_ID2D1Resource, &IID_ID2D1Geometry,
                                   &IID_ID2D1PathGeometry, NULL};
  if (!out) {
    return E_POINTER;
  }
  D2dPath *p = d2d_object(sizeof *p, &methods, ids);
  *out = (ID2D1PathGeometry *)p;
  if (!p) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&p->geometry.resource, f);
  p->geometry.path = p;
  p->geometry.resource.base.destroy = d2d_path_destroy;
  return S_OK;
}

D2D_API D2D1_FILL_MODE d2d_group_mode(ID2D1GeometryGroup *g) {
  return ((D2dPath *)g)->mode;
}

D2D_API UINT32 d2d_group_count(ID2D1GeometryGroup *g) {
  return ((D2dPath *)g)->sources;
}

D2D_API void d2d_group_sources(ID2D1GeometryGroup *g, ID2D1Geometry **out, UINT32 n) {
  D2dPath *p = (D2dPath *)g;
  for (UINT32 i = 0; i < n && i < p->sources; i++) {
    out[i] = p->items[i];
    d2d_add_ref(out[i]);
  }
}

D2D_API HRESULT d2d_create_group(ID2D1Factory *f, D2D1_FILL_MODE mode,
                                 ID2D1Geometry **items, UINT32 n,
                                 ID2D1GeometryGroup **out) {
  static const ID2D1GeometryGroupVtbl methods = {D2D_GEOMETRY_TABLE(ID2D1GeometryGroup),
                                                 d2d_group_mode, d2d_group_count,
                                                 d2d_group_sources};
  static const IID *const ids[] = {&IID_ID2D1Resource, &IID_ID2D1Geometry,
                                   &IID_ID2D1GeometryGroup, NULL};
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (n && !items) {
    return E_INVALIDARG;
  }
  for (UINT32 i = 0; i < n; i++) {
    if (!items[i]) {
      return E_INVALIDARG;
    }
    if (((D2dGeometry *)items[i])->resource.factory != f) {
      return D2DERR_WRONG_FACTORY;
    }
  }
  D2dPath *p = d2d_object(sizeof *p, &methods, ids);
  if (!p) {
    return E_OUTOFMEMORY;
  }
  p->items = calloc(n, sizeof *items);
  if (n && !p->items) {
    free(p);
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&p->geometry.resource, f);
  p->geometry.resource.base.destroy = d2d_path_destroy;
  p->geometry.path = p;
  p->mode = mode;
  p->state = 2;
  p->sources = n;
  for (UINT32 i = 0; i < n; i++) {
    p->items[i] = items[i];
    d2d_add_ref(items[i]);
  }
  *out = (ID2D1GeometryGroup *)p;
  return S_OK;
}
