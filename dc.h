/* Device-context binding and GDI access to a memory render target. */
#ifndef ZIRAN_D2D_DC_H
#define ZIRAN_D2D_DC_H

typedef struct ID2D1GdiInteropRenderTargetVtbl {
  D2D_UNKNOWN_METHODS(ID2D1GdiInteropRenderTarget)
  HRESULT (*GetDC)(ID2D1GdiInteropRenderTarget *, D2D1_DC_INITIALIZE_MODE, HDC *);
  HRESULT (*ReleaseDC)(ID2D1GdiInteropRenderTarget *, const RECT *);
} ID2D1GdiInteropRenderTargetVtbl;

#define ID2D1GdiInteropRenderTarget_GetDC(t, m, out) (t)->lpVtbl->GetDC(t, m, out)
#define ID2D1GdiInteropRenderTarget_ReleaseDC(t, r) (t)->lpVtbl->ReleaseDC(t, r)
#define ID2D1GdiInteropRenderTarget_QueryInterface(t, id, out)                         \
  (t)->lpVtbl->QueryInterface(t, id, out)
#define ID2D1GdiInteropRenderTarget_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1GdiInteropRenderTarget_Release(t) (t)->lpVtbl->Release(t)

D2D_API HRESULT d2d_dc_query(ID2D1GdiInteropRenderTarget *s, REFIID id, void **out) {
  ID2D1RenderTarget *owner = ((D2dInterop *)s)->owner;
  return ID2D1RenderTarget_QueryInterface(owner, id, out);
}

D2D_API ULONG d2d_dc_add(ID2D1GdiInteropRenderTarget *s) {
  return d2d_add_ref(((D2dInterop *)s)->owner);
}

D2D_API ULONG d2d_dc_release(ID2D1GdiInteropRenderTarget *s) {
  return d2d_release(((D2dInterop *)s)->owner);
}

D2D_API HRESULT d2d_bind_dc(ID2D1DCRenderTarget *self, HDC dc, const RECT *r) {
  D2dTarget *t = (D2dTarget *)self;
  if (!t->dc_target || t->drawing) {
    return D2DERR_WRONG_STATE;
  }
  if (!dc || !r || r->left < 0 || r->top < 0 || r->right > dc->size.cx ||
      r->bottom > dc->size.cy || r->right <= r->left || r->bottom <= r->top) {
    return E_INVALIDARG;
  }
  int w = r->right - r->left, h = r->bottom - r->top;
  if (w > INT32_MAX / 4 / h) {
    return E_OUTOFMEMORY;
  }
  BYTE *pixels = (BYTE *)malloc((size_t)4 * w * h);
  if (!pixels) {
    return E_OUTOFMEMORY;
  }
  for (int y = 0; y < h; ++y) {
    memcpy(pixels + y * w * 4, dg_pixel(dc, r->left, r->top + y), 4 * w);
  }
  free(t->surface.pixels);
  t->surface = (D2dSurface){pixels, w, h, w * 4};
  t->clip[0] = (D2dClip){0, 0, w, h};
  t->bound = dc;
  t->region = *r;
  return S_OK;
}

D2D_API HRESULT d2d_dc_present(D2dTarget *t) {
  RECT r = t->region;
  if (r.right > t->bound->size.cx || r.bottom > t->bound->size.cy) {
    return D2DERR_WRONG_STATE;
  }
  for (int y = 0; y < t->surface.height; ++y) {
    memcpy(dg_pixel(t->bound, r.left, r.top + y),
           t->surface.pixels + y * t->surface.stride, t->surface.width * 4);
  }
  return S_OK;
}

D2D_API void d2d_dc_drop(D2dTarget *t) {
  dg_deselect(&t->staging);
  free(t->staging.pixels);
  t->staging = (DwMemoryDC){0};
  t->acquired = FALSE;
}

D2D_API HRESULT d2d_dc_get(ID2D1GdiInteropRenderTarget *s, D2D1_DC_INITIALIZE_MODE mode,
                           HDC *out) {
  D2dTarget *t = d2d_target(((D2dInterop *)s)->owner);
  if (!out || (unsigned)mode > 1) {
    return E_INVALIDARG;
  }
  *out = NULL;
  if (!t->drawing || t->acquired || t->layers || !t->surface.pixels) {
    return D2DERR_WRONG_STATE;
  }
  D2dSurface v = t->surface;
  BYTE *buf = (BYTE *)calloc((size_t)v.width * v.height, 4);
  if (!buf) {
    return E_OUTOFMEMORY;
  }
  if (mode == D2D1_DC_INITIALIZE_MODE_COPY) {
    for (int y = 0; y < v.height; y++) {
      memcpy(buf + 4 * (size_t)v.width * y, v.pixels + (size_t)y * v.stride,
             4 * v.width);
    }
  }
  t->staging = (DwMemoryDC){{v.width, v.height}, buf, NULL, NULL};
  t->acquired = TRUE;
  *out = &t->staging;
  return S_OK;
}

D2D_API HRESULT d2d_dc_put(ID2D1GdiInteropRenderTarget *s, const RECT *dirty) {
  D2dTarget *t = d2d_target(((D2dInterop *)s)->owner);
  if (!t->acquired) {
    return D2DERR_WRONG_STATE;
  }
  D2dSurface v = t->surface;
  RECT r = dirty ? *dirty : (RECT){0, 0, v.width, v.height};
  if (r.left < 0) {
    r.left = 0;
  }
  if (r.right > v.width) {
    r.right = v.width;
  }
  if (r.top < 0) {
    r.top = 0;
  }
  if (r.bottom > v.height) {
    r.bottom = v.height;
  }
  if (r.right > r.left && v.width == t->staging.size.cx &&
      v.height == t->staging.size.cy) {
    for (int y = r.top; y < r.bottom; y++) {
      memcpy(v.pixels + (size_t)y * v.stride + 4 * r.left,
             dg_pixel(&t->staging, r.left, y), 4 * (r.right - r.left));
    }
  }
  d2d_dc_drop(t);
  return S_OK;
}

static const ID2D1GdiInteropRenderTargetVtbl d2d_interop_methods = {
    d2d_dc_query, d2d_dc_add, d2d_dc_release, d2d_dc_get, d2d_dc_put};
#endif
