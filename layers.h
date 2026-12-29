/* A pushed layer owns its transparent intermediate until composition or
 * cancellation. Retain reusable layer resources across the draw interval. */
#ifndef ZIRAN_D2D_LAYERS_H
#define ZIRAN_D2D_LAYERS_H
static const IID IID_ID2D1Layer = {
    0x2cd9069b, 0x12e2, 0x11dc, {0x9f, 0xed, 0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID *const d2d_layer_iids[] = {&IID_ID2D1Resource, &IID_ID2D1Layer, NULL};

typedef struct {
  D2dResource resource;
  D2D1_SIZE_F size;
  int active;
} D2dLayer;

D2D_API HRESULT d2d_layer_query(ID2D1Layer *b, REFIID id, void **out) {
  return d2d_query(b, id, out);
}

D2D_API ULONG d2d_layer_add(ID2D1Layer *b) {
  return d2d_add_ref(b);
}

D2D_API ULONG d2d_layer_release(ID2D1Layer *b) {
  return d2d_release(b);
}

D2D_API void d2d_layer_factory(ID2D1Layer *b, ID2D1Factory **f) {
  d2d_get_factory(b, f);
}

D2D_API D2D1_SIZE_F *d2d_layer_size(ID2D1Layer *b, D2D1_SIZE_F *out) {
  *out = ((D2dLayer *)b)->size;
  return out;
}

static const ID2D1LayerVtbl d2d_layer_methods = {d2d_layer_query, d2d_layer_add,
                                                 d2d_layer_release, d2d_layer_factory,
                                                 d2d_layer_size};

D2D_API HRESULT d2d_create_layer(ID2D1RenderTarget *self, const D2D1_SIZE_F *size,
                                 ID2D1Layer **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (size && (size->width < 0 || size->height < 0)) {
    return E_INVALIDARG;
  }
  D2dLayer *l = (D2dLayer *)d2d_object(sizeof *l, &d2d_layer_methods, d2d_layer_iids);
  if (!l) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&l->resource, d2d_target(self)->resource.factory);
  if (size) {
    l->size = *size;
  }
  *out = (ID2D1Layer *)l;
  return S_OK;
}

struct D2dLayerFrame {
  D2dLayerFrame *prev;
  D2dLayer *layer;
  BYTE *under, *mask;
  int depth;
  FLOAT opacity;
};

D2D_API void d2d_drop_layer(D2dTarget *t) {
  D2dLayerFrame *f = t->layers;
  free(t->surface.pixels);
  t->surface.pixels = f->under;
  t->clips = f->depth - 1;
  t->layers = f->prev;
  if (f->layer) {
    f->layer->active = 0;
    d2d_release(f->layer);
  }
  free(f->mask);
  free(f);
}

D2D_API void d2d_push_layer(ID2D1RenderTarget *self, const D2D1_LAYER_PARAMETERS *p,
                            ID2D1Layer *layer) {
  D2dTarget *t = d2d_target(self);
  D2dLayer *l = (D2dLayer *)layer;
  if (!t->drawing || !p || t->clips == D2D_CLIP_DEPTH) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
    return;
  }
  if (l && l->resource.factory != t->resource.factory) {
    d2d_target_error(t, D2DERR_WRONG_FACTORY);
    return;
  }
  if (l && l->active) {
    d2d_target_error(t, D2DERR_LAYER_ALREADY_IN_USE);
    return;
  }
  if (p->layerOptions != D2D1_LAYER_OPTIONS_NONE) {
    d2d_target_error(t, E_NOTIMPL);
    return;
  }
  size_t bytes = (size_t)t->surface.height * t->surface.stride;
  D2dLayerFrame *f = (D2dLayerFrame *)calloc(1, sizeof *f);
  if (!f) {
    d2d_target_error(t, E_OUTOFMEMORY);
    return;
  }
  BYTE *buffer = (BYTE *)calloc(bytes, 1);
  if (!buffer) {
    free(f);
    d2d_target_error(t, E_OUTOFMEMORY);
    return;
  }
  f->prev = t->layers;
  f->under = t->surface.pixels;
  f->opacity = p->opacity;
  f->layer = l;
  t->layers = f;
  t->surface.pixels = buffer;
  d2d_target_push_clip(self, &p->contentBounds, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
  f->depth = t->clips;
  if (l) {
    l->active = 1;
    d2d_add_ref(l);
  }
  if (p->geometricMask || p->opacityBrush) {
    D2dSurface mask = t->surface;
    mask.pixels = f->mask = (BYTE *)calloc(bytes, 1);
    if (!f->mask) {
      d2d_target_error(t, E_OUTOFMEMORY);
      return;
    }
    D2D1_MATRIX_3X2_F device = d2d_device_matrix(t),
                      matrix = d2d_multiply(&p->maskTransform, &device);
    D2dShape shape = {D2D_SHAPE_RECT, 0, 0, mask.width, mask.height, 0, 0};
    if (p->geometricMask) {
      shape = ((D2dGeometry *)p->geometricMask)->shape;
      matrix = d2d_geometry_matrix((D2dGeometry *)p->geometricMask, &matrix);
    } else {
      matrix = d2d_identity;
    }
    D2dPaint paint = {0};
    paint.solid[3] = 1;
    if (p->opacityBrush && !d2d_prepare_paint(&paint, p->opacityBrush, &device)) {
      return;
    }
    D2dPolygon poly = {0};
    D2dClip full = {0, 0, mask.width, mask.height};
    D2dGeometry *maskGeometry = (D2dGeometry *)p->geometricMask;
    int ok = maskGeometry && maskGeometry->path
                 ? d2d_flatten(&poly, &maskGeometry->path->geometry, &matrix, .05, 1)
                 : d2d_outline(&poly, &shape, &matrix, 0, 0, 0);
    if (!ok || !d2d_fill_polygon(&mask, &poly, &paint, &full,
                                 p->maskAntialiasMode == D2D1_ANTIALIAS_MODE_ALIASED)) {
      d2d_target_error(t, E_OUTOFMEMORY);
    }
    d2d_polygon_free(&poly);
  }
}

D2D_API void d2d_pop_layer(ID2D1RenderTarget *self) {
  D2dTarget *t = d2d_target(self);
  D2dLayerFrame *f = t->layers;
  if (!f || t->clips != f->depth) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
    return;
  }
  const D2dClip *c = &t->clip[t->clips];
  if (SUCCEEDED(t->error) && c->x0 < c->x1 && c->y0 < c->y1) {
    for (int y = (int)c->y0; y < c->y1; y++) {
      for (int x = (int)c->x0; x < c->x1; x++) {
        size_t i = (size_t)y * t->surface.stride + 4 * x;
        BYTE *pixel = t->surface.pixels + i;
        double color[4] = {pixel[0] / 255.0, pixel[1] / 255.0, pixel[2] / 255.0,
                           pixel[3] / 255.0};
        double coverage = fmin(1, fmax(0, f->opacity));
        if (f->mask) {
          coverage *= f->mask[i + 3] / 255.0;
        }
        d2d_blend(f->under + i, color, coverage);
      }
    }
  }
  d2d_drop_layer(t);
}
#endif
