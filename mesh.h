/* A mesh stores triangles in target-independent coordinates. */
typedef struct {
  D2dResource resource;
  D2D1_TRIANGLE *tri;
  size_t count, capacity;
  int state;
} D2dMesh;

typedef struct {
  D2dObject base;
  D2dMesh *mesh;
  HRESULT error;
} D2dTriangles;

D2D_API void d2d_mesh_destroy(void *self) {
  free(((D2dMesh *)self)->tri);
  d2d_resource_destroy(self);
}

D2D_API void d2d_triangles_destroy(void *self) {
  d2d_release(((D2dTriangles *)self)->mesh);
}

D2D_API void d2d_triangles_add(ID2D1TessellationSink *self, const D2D1_TRIANGLE *a,
                               UINT32 n) {
  D2dTriangles *s = (D2dTriangles *)self;
  D2dMesh *m = s->mesh;
  if (!n || m->state != 1 || FAILED(s->error)) {
    return;
  }
  if (!a) {
    s->error = E_POINTER;
    return;
  }
  if (n > SIZE_MAX / sizeof *a - m->count) {
    s->error = E_OUTOFMEMORY;
    return;
  }
  size_t size = m->count + n;
  if (size > m->capacity) {
    size_t cap = size <= SIZE_MAX / sizeof *a / 2 ? size * 2 : size;
    D2D1_TRIANGLE *b = realloc(m->tri, cap * sizeof *a);
    if (!b) {
      s->error = E_OUTOFMEMORY;
      return;
    }
    m->tri = b;
    m->capacity = cap;
  }
  memcpy(m->tri + m->count, a, n * sizeof *a);
  m->count = size;
}

D2D_API HRESULT d2d_triangles_close(ID2D1TessellationSink *self) {
  D2dTriangles *s = (D2dTriangles *)self;
  if (s->mesh->state != 1) {
    return D2DERR_WRONG_STATE;
  }
  s->mesh->state = FAILED(s->error) ? -1 : 2;
  return s->error;
}

D2D_API HRESULT d2d_mesh_open(ID2D1Mesh *self, ID2D1TessellationSink **out) {
  static const ID2D1TessellationSinkVtbl methods = {
      D2D_PATH_UNKNOWN(ID2D1TessellationSink), d2d_triangles_add, d2d_triangles_close};
  static const IID *const ids[] = {&IID_ID2D1TessellationSink, NULL};
  D2dMesh *m = (D2dMesh *)self;
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (m->state) {
    return D2DERR_WRONG_STATE;
  }
  D2dTriangles *s = d2d_object(sizeof *s, &methods, ids);
  if (!s) {
    return E_OUTOFMEMORY;
  }
  s->base.destroy = d2d_triangles_destroy;
  s->mesh = m;
  d2d_add_ref(m);
  m->state = 1;
  *out = (ID2D1TessellationSink *)s;
  return S_OK;
}

D2D_API HRESULT d2d_create_mesh(ID2D1RenderTarget *self, ID2D1Mesh **out) {
  static const ID2D1MeshVtbl methods = {
      D2D_PATH_UNKNOWN(ID2D1Mesh),
      (void (*)(ID2D1Mesh *, ID2D1Factory **))d2d_get_factory, d2d_mesh_open};
  static const IID *const ids[] = {&IID_ID2D1Resource, &IID_ID2D1Mesh, NULL};
  if (!out) {
    return E_POINTER;
  }
  D2dMesh *m = d2d_object(sizeof *m, &methods, ids);
  *out = (ID2D1Mesh *)m;
  if (!m) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&m->resource, d2d_target(self)->resource.factory);
  m->resource.base.destroy = d2d_mesh_destroy;
  return S_OK;
}

D2D_API void d2d_paint_contours(D2dTarget *t, D2dPolygon *p, ID2D1Brush *b,
                                const D2D1_MATRIX_3X2_F *m) {
  D2dPaint paint = {0};
  if (!t->drawing) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
  } else if (b && d2d_prepare_paint(&paint, b, m) &&
             !d2d_fill_polygon(&t->surface, p, &paint, &t->clip[t->clips],
                               t->state.antialiasMode == D2D1_ANTIALIAS_MODE_ALIASED)) {
    d2d_target_error(t, E_OUTOFMEMORY);
  }
}

D2D_API void d2d_paint_path(ID2D1RenderTarget *self, ID2D1Geometry *g, ID2D1Brush *b,
                            FLOAT width) {
  D2dTarget *t = d2d_target(self);
  D2D1_MATRIX_3X2_F m = d2d_device_matrix(t);
  D2dPolygon p = {0};
  if (!d2d_path_polygon(&p, (D2dGeometry *)g, &m, width, .05)) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
  } else {
    d2d_paint_contours(t, &p, b, &m);
  }
  d2d_polygon_free(&p);
}

D2D_API void d2d_fill_mesh(ID2D1RenderTarget *self, ID2D1Mesh *mesh, ID2D1Brush *b) {
  D2dTarget *t = d2d_target(self);
  D2dMesh *src = (D2dMesh *)mesh;
  if (!src || src->state != 2 ||
      t->state.antialiasMode != D2D1_ANTIALIAS_MODE_ALIASED) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
    return;
  }
  D2D1_MATRIX_3X2_F m = d2d_device_matrix(t);
  D2dPolygon p = {0};
  for (size_t i = 0; i < src->count; i++) {
    D2D1_TRIANGLE tri = src->tri[i];
    D2D1_POINT_2F a = tri.point1, u = tri.point2, v = tri.point3;
    if ((u.x - a.x) * (v.y - a.y) < (v.x - a.x) * (u.y - a.y)) {
      u = tri.point3;
      v = tri.point2;
    }
    if (!d2d_polygon_point(&p, &m, a.x, a.y) || !d2d_polygon_point(&p, &m, u.x, u.y) ||
        !d2d_polygon_point(&p, &m, v.x, v.y) || !d2d_polygon_close(&p)) {
      d2d_target_error(t, E_OUTOFMEMORY);
      d2d_polygon_free(&p);
      return;
    }
  }
  d2d_paint_contours(t, &p, b, &m);
  d2d_polygon_free(&p);
}

#undef D2D_PATH_UNKNOWN
