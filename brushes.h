/* Bitmap brushes use the same texel filter as DrawBitmap. The polygon
 * rasterizer supplies device pixel centers and independent edge coverage. */
#ifndef ZIRAN_D2D_BRUSHES_H
#define ZIRAN_D2D_BRUSHES_H
static const IID IID_ID2D1BitmapBrush = {
    0x2cd906aa, 0x12e2, 0x11dc, {0x9f, 0xed, 0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID *const d2d_tile_iids[] = {&IID_ID2D1Resource, &IID_ID2D1Brush,
                                           &IID_ID2D1BitmapBrush, NULL};

typedef struct {
  D2dBrush base;
  ID2D1Bitmap *bitmap;
  D2D1_BITMAP_BRUSH_PROPERTIES props;
} D2dTile;

D2D_API void d2d_tile_set_bitmap(ID2D1BitmapBrush *self, ID2D1Bitmap *b) {
  D2dTile *tile = (D2dTile *)self;
  if (b) {
    d2d_add_ref(b);
  }
  if (tile->bitmap) {
    d2d_release(tile->bitmap);
  }
  tile->bitmap = b;
}

D2D_API void d2d_tile_get_bitmap(ID2D1BitmapBrush *self, ID2D1Bitmap **b) {
  *b = ((D2dTile *)self)->bitmap;
  if (*b) {
    d2d_add_ref(*b);
  }
}

D2D_API void d2d_tile_destroy(void *self) {
  d2d_tile_set_bitmap((ID2D1BitmapBrush *)self, NULL);
  d2d_resource_destroy(self);
}

D2D_API void d2d_tile_set_x(ID2D1BitmapBrush *b, D2D1_EXTEND_MODE v) {
  ((D2dTile *)b)->props.extendModeX = v;
}

D2D_API void d2d_tile_set_y(ID2D1BitmapBrush *b, D2D1_EXTEND_MODE v) {
  ((D2dTile *)b)->props.extendModeY = v;
}

D2D_API void d2d_tile_set_filter(ID2D1BitmapBrush *b,
                                 D2D1_BITMAP_INTERPOLATION_MODE v) {
  ((D2dTile *)b)->props.interpolationMode = v;
}

D2D_API D2D1_EXTEND_MODE d2d_tile_x(ID2D1BitmapBrush *b) {
  return ((D2dTile *)b)->props.extendModeX;
}

D2D_API D2D1_EXTEND_MODE d2d_tile_y(ID2D1BitmapBrush *b) {
  return ((D2dTile *)b)->props.extendModeY;
}

D2D_API D2D1_BITMAP_INTERPOLATION_MODE d2d_tile_filter(ID2D1BitmapBrush *b) {
  return ((D2dTile *)b)->props.interpolationMode;
}

#define D2D_BRUSH_BASE(T)                                                              \
  (HRESULT(*)(T *, REFIID, void **)) d2d_brush_query,                                  \
      (ULONG(*)(T *))d2d_brush_add_ref, (ULONG(*)(T *))d2d_brush_release,              \
      (void (*)(T *, ID2D1Factory **))d2d_brush_factory,                               \
      (void (*)(T *, FLOAT))d2d_brush_set_opacity,                                     \
      (void (*)(T *, const D2D1_MATRIX_3X2_F *))d2d_brush_set_transform,               \
      (FLOAT(*)(T *))d2d_brush_get_opacity,                                            \
      (void (*)(T *, D2D1_MATRIX_3X2_F *))d2d_brush_get_transform
static const ID2D1BitmapBrushVtbl d2d_tile_methods = {D2D_BRUSH_BASE(ID2D1BitmapBrush),
                                                      d2d_tile_set_x,
                                                      d2d_tile_set_y,
                                                      d2d_tile_set_filter,
                                                      d2d_tile_set_bitmap,
                                                      d2d_tile_x,
                                                      d2d_tile_y,
                                                      d2d_tile_filter,
                                                      d2d_tile_get_bitmap};

D2D_API void d2d_init_brush(D2dBrush *b, ID2D1RenderTarget *t,
                            const D2D1_BRUSH_PROPERTIES *p) {
  d2d_resource_init(&b->resource, d2d_target(t)->resource.factory);
  b->opacity = p ? p->opacity : 1;
  b->transform = p ? p->transform : d2d_identity;
}

D2D_API HRESULT d2d_create_tile(ID2D1RenderTarget *t, ID2D1Bitmap *b,
                                const D2D1_BITMAP_BRUSH_PROPERTIES *p,
                                const D2D1_BRUSH_PROPERTIES *props,
                                ID2D1BitmapBrush **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  D2dTile *tile = (D2dTile *)d2d_object(sizeof *tile, &d2d_tile_methods, d2d_tile_iids);
  if (!tile) {
    return E_OUTOFMEMORY;
  }
  d2d_init_brush(&tile->base, t, props);
  tile->base.kind = D2D_BRUSH_TILE;
  tile->base.resource.base.destroy = d2d_tile_destroy;
  if (p) {
    tile->props = *p;
  } else {
    tile->props.interpolationMode = D2D1_BITMAP_INTERPOLATION_MODE_LINEAR;
  }
  *out = (ID2D1BitmapBrush *)tile;
  d2d_tile_set_bitmap(*out, b);
  return S_OK;
}

#include "gradients.h"

D2D_API void d2d_sample_brush(const D2dPaint *paint, int x, int y, double *color) {
  double u, v;
  d2d_apply(&paint->inverse, x + 0.5, y + 0.5, &u, &v);
  if (((const D2dBrush *)paint->brush)->kind != D2D_BRUSH_TILE) {
    d2d_gradient_sample((const D2dGradient *)paint->brush, u, v, color);
    return;
  }
  const D2dTile *tile = (const D2dTile *)paint->brush;
  const D2dBitmap *b = (const D2dBitmap *)tile->bitmap;
  BYTE sample[4] = {0};
  if (b) {
    u *= b->props.dpiX / 96;
    v *= b->props.dpiY / 96;
    d2d_bitmap_sample(b, u, v, tile->props.interpolationMode, tile->props.extendModeX,
                      tile->props.extendModeY, sample);
  }
  double opacity = fmin(1, fmax(0, tile->base.opacity));
  for (int i = 0; i < 4; i++) {
    color[i] = floor(sample[i] * opacity + 0.5) / 255.0;
  }
}
#endif
