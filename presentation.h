/* Portable window hosts present complete BGRA frames. Shared surface targets
 * instead draw directly into a retained, pitched BGRA buffer. */
#ifndef ZIRAN_D2D_PRESENTATION_H
#define ZIRAN_D2D_PRESENTATION_H
static const IID IID_ID2D1HwndRenderTarget = {
    0x2cd90698, 0x12e2, 0x11dc, {0x9f, 0xed, 0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID *const d2d_window_iids[] = {&IID_ID2D1Resource, &IID_ID2D1RenderTarget,
                                             &IID_ID2D1HwndRenderTarget, NULL};

D2D_API HRESULT d2d_create_surface(UINT32 width, UINT32 height, UINT32 stride,
                                   IDXGISurface **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!width || !height || width > D2D_MAX_BITMAP_SIZE ||
      height > D2D_MAX_BITMAP_SIZE || stride < 4 * width ||
      stride > 0x7fffffffu / height) {
    return E_INVALIDARG;
  }
  IDXGISurface *s = (IDXGISurface *)calloc(1, sizeof *s);
  if (!s) {
    return E_OUTOFMEMORY;
  }
  s->pixels = (BYTE *)calloc(height, stride);
  if (!s->pixels) {
    free(s);
    return E_OUTOFMEMORY;
  }
  s->width = width;
  s->height = height;
  s->stride = stride;
  s->references = 1;
  *out = s;
  return S_OK;
}

D2D_API HWND d2d_get_hwnd(ID2D1HwndRenderTarget *self) {
  return ((D2dTarget *)self)->window;
}

D2D_API D2D1_WINDOW_STATE d2d_check_window(ID2D1HwndRenderTarget *self) {
  D2dWindow *host = ((D2dTarget *)self)->window;
  return host->state(host->context);
}

D2D_API HRESULT d2d_window_resize(ID2D1HwndRenderTarget *self,
                                  const D2D1_SIZE_U *size) {
  D2dTarget *t = (D2dTarget *)self;
  if (!size || !size->width || !size->height || size->width > D2D_MAX_BITMAP_SIZE ||
      size->height > D2D_MAX_BITMAP_SIZE) {
    return E_INVALIDARG;
  }
  if (t->drawing || t->acquired || t->clips) {
    return D2DERR_WRONG_STATE;
  }
  if ((UINT32)t->surface.width == size->width &&
      (UINT32)t->surface.height == size->height) {
    return S_OK;
  }
  BYTE *pixels = (BYTE *)calloc(size->width * size->height, 4);
  if (!pixels) {
    return E_OUTOFMEMORY;
  }
  free(t->surface.pixels);
  t->surface =
      (D2dSurface){pixels, (int)size->width, (int)size->height, (int)size->width * 4};
  t->clip[0] = (D2dClip){0, 0, size->width, size->height};
  return S_OK;
}

D2D_API D2dTarget *d2d_presentation_target(ID2D1Factory *factory,
                                           const D2D1_RENDER_TARGET_PROPERTIES *p,
                                           const IID *const *iids) {
  D2dTarget *t = (D2dTarget *)d2d_object(sizeof *t, &d2d_target_methods, iids);
  if (!t) {
    return NULL;
  }
  d2d_resource_init(&t->resource, factory);
  t->resource.base.destroy = d2d_target_destroy;
  t->state.transform = d2d_identity;
  t->gdi_compatible = (p->usage & D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE) != 0;
  t->alpha =
      p->pixelFormat.alphaMode ? p->pixelFormat.alphaMode : D2D1_ALPHA_MODE_IGNORE;
  t->dpi_x = t->dpi_y = 96;
  d2d_target_set_dpi((ID2D1RenderTarget *)t, p->dpiX, p->dpiY);
  return t;
}

D2D_API HRESULT d2d_create_window_target(ID2D1Factory *factory,
                                         const D2D1_RENDER_TARGET_PROPERTIES *p,
                                         const D2D1_HWND_RENDER_TARGET_PROPERTIES *win,
                                         ID2D1HwndRenderTarget **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!win || !win->hwnd || !p || ((unsigned)win->presentOptions & ~3u)) {
    return E_INVALIDARG;
  }
  D2dWindow *host = (D2dWindow *)win->hwnd;
  if (!host->state || !host->present) {
    return E_INVALIDARG;
  }
  if (!d2d_supported(NULL, p)) {
    return WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT;
  }
  D2dTarget *t = d2d_presentation_target(factory, p, d2d_window_iids);
  if (!t) {
    return E_OUTOFMEMORY;
  }
  t->window = host;
  t->present_options = win->presentOptions;
  HRESULT hr = d2d_window_resize((ID2D1HwndRenderTarget *)t, &win->pixelSize);
  if (FAILED(hr)) {
    d2d_release(t);
    return hr;
  }
  *out = (ID2D1HwndRenderTarget *)t;
  return S_OK;
}

D2D_API HRESULT d2d_create_surface_target(ID2D1Factory *factory, IDXGISurface *s,
                                          const D2D1_RENDER_TARGET_PROPERTIES *p,
                                          ID2D1RenderTarget **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!s || !p || !s->pixels || !s->width || !s->height ||
      s->width > D2D_MAX_BITMAP_SIZE || s->height > D2D_MAX_BITMAP_SIZE ||
      s->stride < 4 * s->width || s->stride > 0x7fffffffu / s->height) {
    return E_INVALIDARG;
  }
  if (!d2d_supported(NULL, p) || !p->pixelFormat.alphaMode) {
    return WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT;
  }
  D2dTarget *t = d2d_presentation_target(factory, p, d2d_target_iids);
  if (!t) {
    return E_OUTOFMEMORY;
  }
  IDXGISurface_AddRef(s);
  t->shared = s;
  t->surface = (D2dSurface){s->pixels, (int)s->width, (int)s->height, (int)s->stride};
  t->clip[0] = (D2dClip){0, 0, s->width, s->height};
  *out = (ID2D1RenderTarget *)t;
  return S_OK;
}
#endif
