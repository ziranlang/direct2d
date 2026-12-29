/* Direct2D bitmap resources in the same premultiplied BGRA layout as WIC. */
#ifndef ZIRAN_D2D_BITMAP_H
#define ZIRAN_D2D_BITMAP_H
static const IID IID_ID2D1Bitmap = {
    0xa2296057, 0xea42, 0x4099, {0x98, 0x3b, 0x53, 0x9f, 0xb6, 0x50, 0x54, 0x26}};
static const IID *const d2d_bitmap_iids[] = {&IID_ID2D1Resource, &IID_ID2D1Bitmap,
                                             NULL};

typedef struct {
  D2dResource resource;
  D2D1_BITMAP_PROPERTIES props;
  D2D1_SIZE_U size;
  BYTE *data;
  ID2D1Bitmap *owner;
} D2dBitmap;

D2D_API HRESULT d2d_bitmap_query(ID2D1Bitmap *b, REFIID iid, void **out) {
  return d2d_query(b, iid, out);
}

D2D_API ULONG d2d_bitmap_add_ref(ID2D1Bitmap *b) {
  return d2d_add_ref(b);
}

D2D_API ULONG d2d_bitmap_release(ID2D1Bitmap *b) {
  return d2d_release(b);
}

D2D_API void d2d_bitmap_factory(ID2D1Bitmap *b, ID2D1Factory **out) {
  d2d_get_factory(b, out);
}

D2D_API void d2d_bitmap_destroy(void *b) {
  D2dBitmap *bitmap = (D2dBitmap *)b;
  if (bitmap->owner) {
    d2d_release(bitmap->owner);
  } else {
    free(bitmap->data);
  }
  d2d_resource_destroy(b);
}

D2D_API D2D1_SIZE_F *d2d_bitmap_size(ID2D1Bitmap *self, D2D1_SIZE_F *out) {
  D2dBitmap *b = (D2dBitmap *)self;
  out->width = b->size.width * 96.0f / b->props.dpiX;
  out->height = b->size.height * 96.0f / b->props.dpiY;
  return out;
}

D2D_API D2D1_SIZE_U *d2d_bitmap_pixels(ID2D1Bitmap *self, D2D1_SIZE_U *out) {
  *out = ((D2dBitmap *)self)->size;
  return out;
}

D2D_API D2D1_PIXEL_FORMAT *d2d_bitmap_format(ID2D1Bitmap *self,
                                             D2D1_PIXEL_FORMAT *out) {
  *out = ((D2dBitmap *)self)->props.pixelFormat;
  return out;
}

D2D_API void d2d_bitmap_dpi(ID2D1Bitmap *self, FLOAT *x, FLOAT *y) {
  D2dBitmap *b = (D2dBitmap *)self;
  *x = b->props.dpiX;
  *y = b->props.dpiY;
}

D2D_API int d2d_bitmap_rect(D2D1_RECT_U r, D2D1_SIZE_U size) {
  return r.left < r.right && r.top < r.bottom && r.right <= size.width &&
         r.bottom <= size.height;
}

D2D_API HRESULT d2d_bitmap_upload(ID2D1Bitmap *self, const D2D1_RECT_U *rect,
                                  const void *data, UINT32 pitch) {
  D2dBitmap *b = (D2dBitmap *)self;
  D2D1_RECT_U r = rect ? *rect : (D2D1_RECT_U){0, 0, b->size.width, b->size.height};
  if (!data || !d2d_bitmap_rect(r, b->size) || pitch < 4 * (r.right - r.left)) {
    return E_INVALIDARG;
  }
  for (UINT32 y = r.top; y < r.bottom; y++) {
    memcpy(b->data + 4 * (y * b->size.width + r.left),
           (const BYTE *)data + (size_t)(y - r.top) * pitch, 4 * (r.right - r.left));
  }
  return S_OK;
}

D2D_API HRESULT d2d_bitmap_copy(ID2D1Bitmap *self, const D2D1_POINT_2U *point,
                                ID2D1Bitmap *src, const D2D1_RECT_U *rect) {
  if (!src || ((D2dBitmap *)src)->data == ((D2dBitmap *)self)->data) {
    return E_INVALIDARG;
  }
  D2dBitmap *b = (D2dBitmap *)src, *dest = (D2dBitmap *)self;
  D2D1_RECT_U r = rect ? *rect : (D2D1_RECT_U){0, 0, b->size.width, b->size.height};
  D2D1_POINT_2U p = point ? *point : (D2D1_POINT_2U){0, 0};
  if (!d2d_bitmap_rect(r, b->size) || p.x >= dest->size.width ||
      p.y >= dest->size.height) {
    return E_INVALIDARG;
  }
  D2D1_RECT_U dst = {p.x, p.y, p.x + (r.right - r.left), p.y + (r.bottom - r.top)};
  return d2d_bitmap_upload(self, &dst, b->data + 4 * (r.top * b->size.width + r.left),
                           4 * b->size.width);
}

D2D_API HRESULT d2d_copy_target(ID2D1Bitmap *self, const D2D1_POINT_2U *point,
                                ID2D1RenderTarget *src, const D2D1_RECT_U *rect) {
  if (!src) {
    return E_INVALIDARG;
  }
  D2dTarget *t = d2d_target(src);
  if (t->backing && ((D2dBitmap *)t->backing)->data == ((D2dBitmap *)self)->data) {
    return E_INVALIDARG;
  }
  D2D1_SIZE_U size = {t->surface.width, t->surface.height};
  D2D1_RECT_U r = rect ? *rect : (D2D1_RECT_U){0, 0, size.width, size.height};
  D2D1_POINT_2U p = point ? *point : (D2D1_POINT_2U){0, 0};
  if (!d2d_bitmap_rect(r, size)) {
    return E_INVALIDARG;
  }
  D2D1_RECT_U dest = {p.x, p.y, p.x + (r.right - r.left), p.y + (r.bottom - r.top)};
  return d2d_bitmap_upload(
      self, &dest, t->surface.pixels + (size_t)r.top * t->surface.stride + 4 * r.left,
      t->surface.stride);
}

static const ID2D1BitmapVtbl d2d_bitmap_methods = {
    d2d_bitmap_query, d2d_bitmap_add_ref, d2d_bitmap_release, d2d_bitmap_factory,
    d2d_bitmap_size,  d2d_bitmap_pixels,  d2d_bitmap_format,  d2d_bitmap_dpi,
    d2d_bitmap_copy,  d2d_copy_target,    d2d_bitmap_upload};

#define D2D_MAX_BITMAP_SIZE 16384u

D2D_API HRESULT d2d_create_bitmap(ID2D1RenderTarget *t, D2D1_SIZE_U size,
                                  const void *data, UINT32 pitch,
                                  const D2D1_BITMAP_PROPERTIES *props,
                                  ID2D1Bitmap **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!props || !size.width || !size.height || size.width > 0x3fffffffU / size.height) {
    return E_INVALIDARG;
  }
  if (size.width > D2D_MAX_BITMAP_SIZE || size.height > D2D_MAX_BITMAP_SIZE) {
    return (HRESULT)0x8899001d; /* D2DERR_EXCEEDS_MAX_BITMAP_SIZE */
  }
  D2D1_BITMAP_PROPERTIES p = *props;
  if (!p.pixelFormat.format) {
    p.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
  }
  if (!p.pixelFormat.alphaMode) {
    p.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
  }
  if (p.pixelFormat.format != DXGI_FORMAT_B8G8R8A8_UNORM ||
      p.pixelFormat.alphaMode != D2D1_ALPHA_MODE_PREMULTIPLIED) {
    return WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT;
  }
  if (!p.dpiX && !p.dpiY) {
    p.dpiX = p.dpiY = 96;
  }
  if (!(p.dpiX > 0 && p.dpiY > 0)) {
    return E_INVALIDARG;
  }
  D2dBitmap *b =
      (D2dBitmap *)d2d_object(sizeof *b, &d2d_bitmap_methods, d2d_bitmap_iids);
  if (!b) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&b->resource, d2d_target(t)->resource.factory);
  b->resource.base.destroy = d2d_bitmap_destroy;
  b->size = size;
  b->props = p;
  b->data = (BYTE *)calloc(size.width * size.height, 4);
  if (!b->data) {
    d2d_release(b);
    return E_OUTOFMEMORY;
  }
  if (data) {
    HRESULT hr = d2d_bitmap_upload((ID2D1Bitmap *)b, NULL, data, pitch);
    if (FAILED(hr)) {
      d2d_release(b);
      return hr;
    }
  }
  *out = (ID2D1Bitmap *)b;
  return S_OK;
}

D2D_API HRESULT d2d_wic_bitmap(ID2D1RenderTarget *t, IWICBitmapSource *src,
                               const D2D1_BITMAP_PROPERTIES *props, ID2D1Bitmap **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!src) {
    return E_INVALIDARG;
  }
  D2D1_SIZE_U size;
  WICPixelFormatGUID fmt;
  HRESULT hr = IWICBitmapSource_GetSize(src, &size.width, &size.height);
  if (FAILED(hr)) {
    return hr;
  }
  hr = IWICBitmapSource_GetPixelFormat(src, &fmt);
  if (FAILED(hr)) {
    return hr;
  }
  if (!d2d_guid_equal(&fmt, &GUID_WICPixelFormat32bppPBGRA)) {
    return WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT;
  }
  D2D1_BITMAP_PROPERTIES defaults = {0};
  hr = d2d_create_bitmap(t, size, NULL, 0, props ? props : &defaults, out);
  if (FAILED(hr)) {
    return hr;
  }
  hr = IWICBitmapSource_CopyPixels(src, NULL, size.width * 4,
                                   size.width * size.height * 4,
                                   ((D2dBitmap *)*out)->data);
  if (FAILED(hr)) {
    d2d_release(*out);
    *out = NULL;
  }
  return hr;
}

D2D_API int d2d_extend(int x, int n, D2D1_EXTEND_MODE mode) {
  if (x >= 0 && x < n) {
    return x;
  }
  if (mode == D2D1_EXTEND_MODE_CLAMP) {
    return x < 0 ? 0 : n - 1;
  }
  int period = mode == D2D1_EXTEND_MODE_WRAP ? n : 2 * n;
  x %= period;
  if (x < 0) {
    x += period;
  }
  return x < n ? x : period - 1 - x;
}

D2D_API const BYTE *d2d_texel(const D2dBitmap *b, int x, int y, D2D1_EXTEND_MODE ex,
                              D2D1_EXTEND_MODE ey) {
  x = d2d_extend(x, b->size.width, ex);
  y = d2d_extend(y, b->size.height, ey);
  return b->data + 4 * (y * b->size.width + x);
}

D2D_API void d2d_bitmap_sample(const D2dBitmap *b, double x, double y,
                               D2D1_BITMAP_INTERPOLATION_MODE mode, D2D1_EXTEND_MODE ex,
                               D2D1_EXTEND_MODE ey, BYTE *color) {
  if (!(fabs(x) < 2147483646.0 && fabs(y) < 2147483646.0)) {
    memset(color, 0, 4);
    return;
  }
  if (mode == D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR) {
    const BYTE *p = d2d_texel(b, (int)floor(x), (int)floor(y), ex, ey);
    for (int i = 0; i < 4; i++) {
      color[i] = p[i];
    }
    return;
  }
  // Linear samples straddle the neighboring texel centers.
  int u = (int)floor(x - 0.5), v = (int)floor(y - 0.5);
  double fx = x - 0.5 - u, fy = y - 0.5 - v;
  const BYTE *a = d2d_texel(b, u, v, ex, ey), *r = d2d_texel(b, u + 1, v, ex, ey),
             *d = d2d_texel(b, u, v + 1, ex, ey),
             *q = d2d_texel(b, u + 1, v + 1, ex, ey);
  for (int i = 0; i < 4; i++) {
    double top = a[i] + fx * (r[i] - a[i]), bottom = d[i] + fx * (q[i] - d[i]);
    // The BGRA8 sampler rounds each interpolation pass separately.
    top = floor(top + 0.5);
    bottom = floor(bottom + 0.5);
    color[i] = (BYTE)(top + fy * (bottom - top) + 0.5);
  }
}

/* Both filters sample the texel exactly for an integer translation at 1:1.
 * Blend premultiplied bytes in pairs, keeping each product within 16 bits. */
D2D_API UINT32 d2d_over_pair(UINT32 source, UINT32 pair, UINT32 inverse) {
  UINT32 p = (pair & 0x00ff00ffu) * inverse + 0x00800080u;
  UINT32 weighted = ((p + ((p >> 8) & 0x00ff00ffu)) >> 8) & 0x00ff00ffu;
  UINT32 sum = (source & 0x00ff00ffu) + weighted;
  // Expand a carry into a saturated byte for additive PBGRA colors.
  UINT32 carry = sum & 0x01000100u;
  return (sum | (carry - (carry >> 8))) & 0x00ff00ffu;
}

D2D_API void d2d_bitmap_row(BYTE *dst, const BYTE *src, int count) {
  for (int i = 0; i < count; i++, dst += 4, src += 4) {
    unsigned inverse = 255 - src[3];
    if (!inverse) {
      memcpy(dst, src, 4);
      continue;
    }
    UINT32 d, s;
    memcpy(&d, dst, 4);
    memcpy(&s, src, 4);
    d = d2d_over_pair(s, d, inverse) | (d2d_over_pair(s >> 8, d >> 8, inverse) << 8);
    memcpy(dst, &d, 4);
  }
}

D2D_API HRESULT d2d_shared_bitmap(ID2D1RenderTarget *self, REFIID iid, void *data,
                                  const D2D1_BITMAP_PROPERTIES *props,
                                  ID2D1Bitmap **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!d2d_guid_equal(iid, &IID_ID2D1Bitmap)) {
    return E_NOTIMPL;
  }
  D2dBitmap *src = (D2dBitmap *)data;
  if (!src) {
    return E_INVALIDARG;
  }
  if (src->resource.factory != d2d_target(self)->resource.factory) {
    return D2DERR_WRONG_FACTORY;
  }
  D2D1_BITMAP_PROPERTIES p = src->props;
  if (props) {
    if ((props->pixelFormat.format &&
         props->pixelFormat.format != p.pixelFormat.format) ||
        (props->pixelFormat.alphaMode &&
         props->pixelFormat.alphaMode != p.pixelFormat.alphaMode)) {
      return WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT;
    }
    if (props->dpiX || props->dpiY) {
      if (!(props->dpiX > 0 && props->dpiY > 0)) {
        return E_INVALIDARG;
      }
      p.dpiX = props->dpiX;
      p.dpiY = props->dpiY;
    }
  }
  D2dBitmap *b =
      (D2dBitmap *)d2d_object(sizeof *b, &d2d_bitmap_methods, d2d_bitmap_iids);
  if (!b) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&b->resource, src->resource.factory);
  b->resource.base.destroy = d2d_bitmap_destroy;
  b->owner = src->owner ? src->owner : (ID2D1Bitmap *)src;
  d2d_add_ref(b->owner);
  b->size = src->size;
  b->props = p;
  b->data = src->data;
  *out = (ID2D1Bitmap *)b;
  return S_OK;
}

D2D_API void d2d_bitmap_paint(ID2D1RenderTarget *self, ID2D1Bitmap *bitmap,
                              const D2D1_RECT_F *dest, FLOAT opacity,
                              D2D1_BITMAP_INTERPOLATION_MODE mode,
                              const D2D1_RECT_F *source, const D2dPaint *mask) {
  D2dTarget *t = d2d_target(self);
  if (!t->drawing) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
    return;
  }
  if (bitmap && t->backing &&
      ((D2dBitmap *)bitmap)->data == ((D2dBitmap *)t->backing)->data) {
    d2d_target_error(t, (HRESULT)0x88990025);
    return;
  }
  if (!bitmap || opacity <= 0) {
    return;
  }
  D2dBitmap *b = (D2dBitmap *)bitmap;
  D2D1_SIZE_F size = ID2D1Bitmap_GetSize(bitmap);
  D2D1_RECT_F full = {0, 0, size.width, size.height};
  D2D1_RECT_F src = source ? *source : full, dst = dest ? *dest : full;
  if (dst.left >= dst.right || dst.top >= dst.bottom || src.left >= src.right ||
      src.top >= src.bottom) {
    return;
  }
  D2D1_MATRIX_3X2_F m = d2d_device_matrix(t);
  const D2dClip *clip = &t->clip[t->clips];
  if (clip->x0 >= clip->x1 || clip->y0 >= clip->y1) {
    return;
  }
  double l = clip->x1, r = clip->x0, top = clip->y1, bottom = clip->y0;
  for (int i = 0; i < 4; i++) {
    double x, y;
    d2d_apply(&m, i & 1 ? dst.right : dst.left, i & 2 ? dst.bottom : dst.top, &x, &y);
    l = fmin(l, x);
    r = fmax(r, x);
    top = fmin(top, y);
    bottom = fmax(bottom, y);
  }
  if (!D2D1InvertMatrix(&m)) {
    return;
  }
  int x0 = (int)floor(fmax(l, clip->x0)), x1 = (int)ceil(fmin(r, clip->x1));
  int y0 = (int)floor(fmax(top, clip->y0)), y1 = (int)ceil(fmin(bottom, clip->y1));
  double sx = (src.right - src.left) / (dst.right - dst.left),
         sy = (src.bottom - src.top) / (dst.bottom - dst.top);
  if (x0 >= x1 || y0 >= y1) {
    return;
  }
  if (!mask && opacity == 1 && m._11 == 1 && m._22 == 1 && !m._12 && !m._21 &&
      b->props.dpiX == 96 && b->props.dpiY == 96 && sx == 1 && sy == 1 &&
      clip->x0 <= x0 && clip->y0 <= y0 && clip->x1 >= x1 && clip->y1 >= y1 &&
      floor(l) == l && floor(top) == top && floor(r) == r && floor(bottom) == bottom) {
    double u = src.left + ((double)x0 + m._31 - dst.left),
           v = src.top + ((double)y0 + m._32 - dst.top);
    if (u >= 0 && v >= 0 && u == floor(u) && v == floor(v) &&
        u + (x1 - x0) <= b->size.width && v + (y1 - y0) <= b->size.height) {
      for (int y = y0; y < y1; y++) {
        const BYTE *from =
            b->data + 4 * (((UINT32)v + (y - y0)) * b->size.width + (UINT32)u);
        d2d_bitmap_row(t->surface.pixels + (size_t)y * t->surface.stride + 4 * x0, from,
                       x1 - x0);
      }
      return;
    }
  }
  for (int y = y0; y < y1; y++) {
    BYTE *row = t->surface.pixels + (size_t)y * t->surface.stride;
    for (int x = x0; x < x1; x++) {
      double u, v;
      d2d_apply(&m, x + 0.5, y + 0.5, &u, &v);
      if (u < dst.left || u >= dst.right || v < dst.top || v >= dst.bottom) {
        continue;
      }
      u = (src.left + (u - dst.left) * sx) * b->props.dpiX / 96;
      v = (src.top + (v - dst.top) * sy) * b->props.dpiY / 96;
      if (!(u >= 0 && u < b->size.width && v >= 0 && v < b->size.height)) {
        continue;
      }
      BYTE color[4];
      d2d_bitmap_sample(b, u, v, mode, D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP,
                        color);
      if (mask) {
        double sample[4];
        if (mask->brush) {
          d2d_sample_brush(mask, x, y, sample);
        }
        d2d_blend(row + 4 * x, mask->brush ? sample : mask->solid,
                  color[3] / 255.0 * d2d_clip_coverage(clip, x, y, 0));
        continue;
      }
      // Quantize premultiplied source channels before source-over blending.
      double weight = fmin(opacity, 1) * d2d_clip_coverage(clip, x, y, 0);
      int inverse = 255 - (int)(color[3] * weight + 0.5);
      BYTE *pixel = row + 4 * x;
      for (int i = 0; i < 4; i++) {
        int value = (int)(color[i] * weight + 0.5) + (pixel[i] * inverse + 127) / 255;
        pixel[i] = (BYTE)(value > 255 ? 255 : value);
      }
    }
  }
}

D2D_API void d2d_draw_bitmap(ID2D1RenderTarget *self, ID2D1Bitmap *bitmap,
                             const D2D1_RECT_F *dest, FLOAT opacity,
                             D2D1_BITMAP_INTERPOLATION_MODE mode,
                             const D2D1_RECT_F *source) {
  d2d_bitmap_paint(self, bitmap, dest, opacity, mode, source, NULL);
}
#endif
