/* Gradient stops are immutable snapshots shared by linear and radial brushes. */
#ifndef ZIRAN_D2D_GRADIENTS_H
#define ZIRAN_D2D_GRADIENTS_H
static const IID IID_ID2D1GradientStopCollection = {
    0x2cd906a7, 0x12e2, 0x11dc, {0x9f, 0xed, 0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID *const d2d_stops_iids[] = {&IID_ID2D1Resource,
                                            &IID_ID2D1GradientStopCollection, NULL};

typedef struct {
  D2dResource resource;
  UINT count;
  D2D1_GRADIENT_STOP *stops;
  D2D1_GAMMA gamma;
  D2D1_EXTEND_MODE extend;
} D2dStops;

D2D_API HRESULT d2d_stops_query(ID2D1GradientStopCollection *s, REFIID id, void **out) {
  return d2d_query(s, id, out);
}

D2D_API ULONG d2d_stops_add(ID2D1GradientStopCollection *s) {
  return d2d_add_ref(s);
}

D2D_API ULONG d2d_stops_release(ID2D1GradientStopCollection *s) {
  return d2d_release(s);
}

D2D_API void d2d_stops_factory(ID2D1GradientStopCollection *s, ID2D1Factory **out) {
  d2d_get_factory(s, out);
}

D2D_API UINT d2d_stops_count(ID2D1GradientStopCollection *s) {
  return ((D2dStops *)s)->count;
}

D2D_API D2D1_GAMMA d2d_stops_gamma(ID2D1GradientStopCollection *s) {
  return ((D2dStops *)s)->gamma;
}

D2D_API D2D1_EXTEND_MODE d2d_stops_extend(ID2D1GradientStopCollection *s) {
  return ((D2dStops *)s)->extend;
}

D2D_API void d2d_stops_get(ID2D1GradientStopCollection *self, D2D1_GRADIENT_STOP *out,
                           UINT n) {
  D2dStops *s = (D2dStops *)self;
  for (UINT i = 0; i < n; i++) {
    out[i] = i < s->count ? s->stops[i] : (D2D1_GRADIENT_STOP){0};
  }
}

D2D_API void d2d_stops_destroy(void *self) {
  free(((D2dStops *)self)->stops);
  d2d_resource_destroy(self);
}

static const ID2D1GradientStopCollectionVtbl d2d_stops_methods = {
    d2d_stops_query, d2d_stops_add, d2d_stops_release, d2d_stops_factory,
    d2d_stops_count, d2d_stops_get, d2d_stops_gamma,   d2d_stops_extend};

D2D_API HRESULT d2d_create_stops(ID2D1RenderTarget *t, const D2D1_GRADIENT_STOP *stops,
                                 UINT count, D2D1_GAMMA gamma, D2D1_EXTEND_MODE extend,
                                 ID2D1GradientStopCollection **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!stops || !count || (unsigned)gamma > 1 || (unsigned)extend > 2) {
    return E_INVALIDARG;
  }
  D2dStops *s = (D2dStops *)d2d_object(sizeof *s, &d2d_stops_methods, d2d_stops_iids);
  if (!s) {
    return E_OUTOFMEMORY;
  }
  s->stops = (D2D1_GRADIENT_STOP *)calloc(count, sizeof *stops);
  if (!s->stops) {
    d2d_release(s);
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&s->resource, d2d_target(t)->resource.factory);
  s->resource.base.destroy = d2d_stops_destroy;
  memcpy(s->stops, stops, count * sizeof *stops);
  s->count = count;
  s->gamma = gamma;
  s->extend = extend;
  *out = (ID2D1GradientStopCollection *)s;
  return S_OK;
}

typedef struct {
  D2dBrush base;
  ID2D1GradientStopCollection *collection;
  D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES linear;
  D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES radial;
} D2dGradient;

D2D_API void d2d_gradient_destroy(void *self) {
  d2d_release(((D2dGradient *)self)->collection);
  d2d_resource_destroy(self);
}

D2D_API double d2d_gradient_position(const D2dGradient *g, double x, double y) {
  if (g->base.kind == D2D_BRUSH_LINEAR) {
    D2D1_POINT_2F a = g->linear.startPoint, b = g->linear.endPoint;
    double dx = b.x - a.x, dy = b.y - a.y, len = dx * dx + dy * dy;
    return len ? ((x - a.x) * dx + (y - a.y) * dy) / len : 1;
  }
  // Normalize the ellipse to a circle. Intersect the ray from the focal
  // point through the sample with the circle and use the distance ratio.
  const D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES *p = &g->radial;
  if (p->radiusX <= 0 || p->radiusY <= 0) {
    return 1;
  }
  double ox = p->gradientOriginOffset.x / (double)p->radiusX,
         oy = p->gradientOriginOffset.y / (double)p->radiusY;
  double dx = (x - p->center.x) / p->radiusX - ox,
         dy = (y - p->center.y) / p->radiusY - oy;
  double len = dx * dx + dy * dy, dot = dx * ox + dy * oy;
  if (!len) {
    return 0;
  }
  double disc = dot * dot + len * (1 - ox * ox - oy * oy);
  if (disc < 0) {
    return 1;
  }
  double edge = sqrt(disc) - dot;
  return edge > 0 ? len / edge : 1;
}

D2D_API double d2d_gradient_channel(double a, double b, double f, D2D1_GAMMA gamma) {
  if (gamma == D2D1_GAMMA_1_0) {
    return a + (b - a) * f;
  }
  double start = pow(fmax(a, 0), 2.2), end = pow(fmax(b, 0), 2.2);
  return pow(start + (end - start) * f, 1.0 / 2.2);
}

D2D_API void d2d_gradient_sample(const D2dGradient *g, double x, double y,
                                 double *out) {
  const D2dStops *s = (const D2dStops *)g->collection;
  double v = d2d_gradient_position(g, x, y);
  if (s->extend == D2D1_EXTEND_MODE_WRAP) {
    v -= floor(v);
  }
  if (s->extend == D2D1_EXTEND_MODE_MIRROR) {
    v = 1 - fabs(1 - (v - 2 * floor(v / 2)));
  }
  UINT lo = 0, hi = s->count;
  while (lo < hi) {
    UINT mid = lo + (hi - lo) / 2;
    if (s->stops[mid].position <= v) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  const D2D1_GRADIENT_STOP *a = &s->stops[lo ? lo - 1 : 0],
                           *b = &s->stops[lo < s->count ? lo : s->count - 1];
  double f = a == b ? 0 : (v - a->position) / (b->position - a->position);
  double alpha = (a->color.a + (b->color.a - a->color.a) * f) * g->base.opacity;
  out[3] = fmin(1, fmax(0, alpha));
  out[0] = d2d_gradient_channel(a->color.b, b->color.b, f, s->gamma) * out[3];
  out[1] = d2d_gradient_channel(a->color.g, b->color.g, f, s->gamma) * out[3];
  out[2] = d2d_gradient_channel(a->color.r, b->color.r, f, s->gamma) * out[3];
}

static const IID IID_ID2D1LinearGradientBrush = {
    0x2cd906ab, 0x12e2, 0x11dc, {0x9f, 0xed, 0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID *const d2d_linear_iids[] = {&IID_ID2D1Resource, &IID_ID2D1Brush,
                                             &IID_ID2D1LinearGradientBrush, NULL};

D2D_API void d2d_linear_set_startPoint(ID2D1LinearGradientBrush *b, D2D1_POINT_2F v) {
  ((D2dGradient *)b)->linear.startPoint = v;
}

D2D_API void d2d_linear_set_endPoint(ID2D1LinearGradientBrush *b, D2D1_POINT_2F v) {
  ((D2dGradient *)b)->linear.endPoint = v;
}

D2D_API D2D1_POINT_2F *d2d_linear_get_startPoint(ID2D1LinearGradientBrush *b,
                                                 D2D1_POINT_2F *out) {
  *out = ((D2dGradient *)b)->linear.startPoint;
  return out;
}

D2D_API D2D1_POINT_2F *d2d_linear_get_endPoint(ID2D1LinearGradientBrush *b,
                                               D2D1_POINT_2F *out) {
  *out = ((D2dGradient *)b)->linear.endPoint;
  return out;
}

D2D_API void d2d_linear_collection(ID2D1LinearGradientBrush *b,
                                   ID2D1GradientStopCollection **out) {
  *out = ((D2dGradient *)b)->collection;
  d2d_add_ref(*out);
}

static const ID2D1LinearGradientBrushVtbl d2d_linear_methods = {
    D2D_BRUSH_BASE(ID2D1LinearGradientBrush),
    d2d_linear_set_startPoint,
    d2d_linear_set_endPoint,
    d2d_linear_get_startPoint,
    d2d_linear_get_endPoint,
    d2d_linear_collection};

D2D_API HRESULT d2d_create_linear(ID2D1RenderTarget *t,
                                  const D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES *p,
                                  const D2D1_BRUSH_PROPERTIES *props,
                                  ID2D1GradientStopCollection *stops,
                                  ID2D1LinearGradientBrush **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!p || !stops) {
    return E_INVALIDARG;
  }
  D2dGradient *g =
      (D2dGradient *)d2d_object(sizeof *g, &d2d_linear_methods, d2d_linear_iids);
  if (!g) {
    return E_OUTOFMEMORY;
  }
  d2d_init_brush(&g->base, t, props);
  g->base.kind = D2D_BRUSH_LINEAR;
  g->base.resource.base.destroy = d2d_gradient_destroy;
  g->collection = stops;
  d2d_add_ref(stops);
  g->linear = *p;
  *out = (ID2D1LinearGradientBrush *)g;
  return S_OK;
}

static const IID IID_ID2D1RadialGradientBrush = {
    0x2cd906ac, 0x12e2, 0x11dc, {0x9f, 0xed, 0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID *const d2d_radial_iids[] = {&IID_ID2D1Resource, &IID_ID2D1Brush,
                                             &IID_ID2D1RadialGradientBrush, NULL};

D2D_API void d2d_radial_set_center(ID2D1RadialGradientBrush *b, D2D1_POINT_2F v) {
  ((D2dGradient *)b)->radial.center = v;
}

D2D_API void d2d_radial_set_gradientOriginOffset(ID2D1RadialGradientBrush *b,
                                                 D2D1_POINT_2F v) {
  ((D2dGradient *)b)->radial.gradientOriginOffset = v;
}

D2D_API void d2d_radial_set_radiusX(ID2D1RadialGradientBrush *b, FLOAT v) {
  ((D2dGradient *)b)->radial.radiusX = v;
}

D2D_API void d2d_radial_set_radiusY(ID2D1RadialGradientBrush *b, FLOAT v) {
  ((D2dGradient *)b)->radial.radiusY = v;
}

D2D_API D2D1_POINT_2F *d2d_radial_get_center(ID2D1RadialGradientBrush *b,
                                             D2D1_POINT_2F *out) {
  *out = ((D2dGradient *)b)->radial.center;
  return out;
}

D2D_API D2D1_POINT_2F *d2d_radial_get_gradientOriginOffset(ID2D1RadialGradientBrush *b,
                                                           D2D1_POINT_2F *out) {
  *out = ((D2dGradient *)b)->radial.gradientOriginOffset;
  return out;
}

D2D_API FLOAT d2d_radial_get_radiusX(ID2D1RadialGradientBrush *b) {
  return ((D2dGradient *)b)->radial.radiusX;
}

D2D_API FLOAT d2d_radial_get_radiusY(ID2D1RadialGradientBrush *b) {
  return ((D2dGradient *)b)->radial.radiusY;
}

D2D_API void d2d_radial_collection(ID2D1RadialGradientBrush *b,
                                   ID2D1GradientStopCollection **out) {
  *out = ((D2dGradient *)b)->collection;
  d2d_add_ref(*out);
}

static const ID2D1RadialGradientBrushVtbl d2d_radial_methods = {
    D2D_BRUSH_BASE(ID2D1RadialGradientBrush),
    d2d_radial_set_center,
    d2d_radial_set_gradientOriginOffset,
    d2d_radial_set_radiusX,
    d2d_radial_set_radiusY,
    d2d_radial_get_center,
    d2d_radial_get_gradientOriginOffset,
    d2d_radial_get_radiusX,
    d2d_radial_get_radiusY,
    d2d_radial_collection};

D2D_API HRESULT d2d_create_radial(ID2D1RenderTarget *t,
                                  const D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES *p,
                                  const D2D1_BRUSH_PROPERTIES *props,
                                  ID2D1GradientStopCollection *stops,
                                  ID2D1RadialGradientBrush **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!p || !stops) {
    return E_INVALIDARG;
  }
  D2dGradient *g =
      (D2dGradient *)d2d_object(sizeof *g, &d2d_radial_methods, d2d_radial_iids);
  if (!g) {
    return E_OUTOFMEMORY;
  }
  d2d_init_brush(&g->base, t, props);
  g->base.kind = D2D_BRUSH_RADIAL;
  g->base.resource.base.destroy = d2d_gradient_destroy;
  g->collection = stops;
  d2d_add_ref(stops);
  g->radial = *p;
  *out = (ID2D1RadialGradientBrush *)g;
  return S_OK;
}
#endif
