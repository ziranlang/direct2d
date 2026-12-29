/* Drawing state is independent of the target's DPI, clips and drawing session. */
#ifndef ZIRAN_D2D_STATE_H
#define ZIRAN_D2D_STATE_H

typedef struct {
  D2dResource resource;
  D2D1_DRAWING_STATE_DESCRIPTION description;
  IDWriteRenderingParams *params;
} D2dBlock;

D2D_API void d2d_replace_params(IDWriteRenderingParams **slot,
                                IDWriteRenderingParams *params) {
  if (params) {
    IDWriteRenderingParams_AddRef(params);
  }
  IDWriteRenderingParams *old = *slot;
  *slot = params;
  if (old) {
    IDWriteRenderingParams_Release(old);
  }
}

D2D_API void d2d_return_params(IDWriteRenderingParams *params,
                               IDWriteRenderingParams **out) {
  if (params) {
    IDWriteRenderingParams_AddRef(params);
  }
  *out = params;
}

D2D_API HRESULT d2d_block_query(ID2D1DrawingStateBlock *b, REFIID iid, void **out) {
  return d2d_query(b, iid, out);
}

D2D_API ULONG d2d_block_add_ref(ID2D1DrawingStateBlock *b) {
  return d2d_add_ref(b);
}

D2D_API ULONG d2d_block_release(ID2D1DrawingStateBlock *b) {
  return d2d_release(b);
}

D2D_API void d2d_block_factory(ID2D1DrawingStateBlock *b, ID2D1Factory **f) {
  d2d_get_factory(b, f);
}

D2D_API void d2d_block_get(ID2D1DrawingStateBlock *b,
                           D2D1_DRAWING_STATE_DESCRIPTION *d) {
  *d = ((D2dBlock *)b)->description;
}

D2D_API void d2d_block_set(ID2D1DrawingStateBlock *b,
                           const D2D1_DRAWING_STATE_DESCRIPTION *d) {
  ((D2dBlock *)b)->description = *d;
}

D2D_API void d2d_block_set_params(ID2D1DrawingStateBlock *b,
                                  IDWriteRenderingParams *p) {
  d2d_replace_params(&((D2dBlock *)b)->params, p);
}

D2D_API void d2d_block_get_params(ID2D1DrawingStateBlock *b,
                                  IDWriteRenderingParams **p) {
  d2d_return_params(((D2dBlock *)b)->params, p);
}

D2D_API void d2d_block_destroy(void *b) {
  d2d_replace_params(&((D2dBlock *)b)->params, NULL);
  d2d_resource_destroy(b);
}

static const ID2D1DrawingStateBlockVtbl d2d_block_methods = {
    d2d_block_query, d2d_block_add_ref, d2d_block_release,    d2d_block_factory,
    d2d_block_get,   d2d_block_set,     d2d_block_set_params, d2d_block_get_params};
static const IID *const d2d_block_iids[] = {&IID_ID2D1Resource,
                                            &IID_ID2D1DrawingStateBlock, NULL};

D2D_API HRESULT d2d_factory_block(ID2D1Factory *f,
                                  const D2D1_DRAWING_STATE_DESCRIPTION *d,
                                  IDWriteRenderingParams *p,
                                  ID2D1DrawingStateBlock **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  D2dBlock *b = (D2dBlock *)d2d_object(sizeof *b, &d2d_block_methods, d2d_block_iids);
  if (!b) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&b->resource, f);
  b->resource.base.destroy = d2d_block_destroy;
  if (d) {
    b->description = *d;
  } else {
    b->description.transform = d2d_identity;
  }
  d2d_replace_params(&b->params, p);
  *out = (ID2D1DrawingStateBlock *)b;
  return S_OK;
}

D2D_API void d2d_target_set_params(ID2D1RenderTarget *t, IDWriteRenderingParams *p) {
  d2d_replace_params(&((D2dTarget *)t)->params, p);
}

D2D_API void d2d_target_get_params(ID2D1RenderTarget *t, IDWriteRenderingParams **p) {
  d2d_return_params(((D2dTarget *)t)->params, p);
}

D2D_API void d2d_save(ID2D1RenderTarget *self, ID2D1DrawingStateBlock *block) {
  D2dTarget *t = (D2dTarget *)self;
  ID2D1DrawingStateBlock_SetDescription(block, &t->state);
  ID2D1DrawingStateBlock_SetTextRenderingParams(block, t->params);
}

D2D_API void d2d_restore(ID2D1RenderTarget *self, ID2D1DrawingStateBlock *block) {
  D2dTarget *t = (D2dTarget *)self;
  IDWriteRenderingParams *p = NULL;
  ID2D1DrawingStateBlock_GetDescription(block, &t->state);
  ID2D1DrawingStateBlock_GetTextRenderingParams(block, &p);
  if (t->params) {
    IDWriteRenderingParams_Release(t->params);
  }
  t->params = p;
}
#endif
