/* Sweep the two sets of edges together. Between successive vertices or
 * crossings the selected spans are trapezoids. The same spans drive area,
 * relation tests, Boolean fills and triangle output. */
typedef struct {
  double x, y, slope, end;
  int source, dir;
} D2dEdge;

D2D_API double d2d_edge_x(const D2dEdge *e, double y) {
  return e->x + (y - e->y) * e->slope;
}

D2D_API int d2d_edges(const D2dPolygon *p, int source, D2dEdge *edges, int n) {
  int start = 0;
  for (int c = 0; c < p->contours; c++) {
    int end = p->ends[c];
    for (int i = start; i < end; i++) {
      int j = i + 1 < end ? i + 1 : start;
      double x = p->xy[2 * i], y = p->xy[2 * i + 1], u = p->xy[2 * j],
             v = p->xy[2 * j + 1];
      if (y == v) {
        continue;
      }
      D2dEdge *e = edges + n++;
      e->dir = y < v ? 1 : -1;
      e->x = y < v ? x : u;
      e->y = y < v ? y : v;
      e->end = y < v ? v : y;
      e->slope = (u - x) / (v - y);
      e->source = source;
    }
    start = end;
  }
  return n;
}

/* A boundary follows the filled side clockwise. Side edges are the transitions
 * in a scan band, horizontal edges are the symmetric difference between the
 * bottom intervals of the previous band and the top intervals of this one. */
typedef struct {
  D2D1_POINT_2F a, b;
  size_t next;
  int used;
} D2dRimEdge;

typedef struct {
  D2dRimEdge *edges;
  size_t count, capacity;
} D2dRim;

D2D_API int d2d_same_vertex(D2D1_POINT_2F a, D2D1_POINT_2F b) {
  return a.x == b.x && a.y == b.y;
}

D2D_API int d2d_rim_add(D2dRim *rim, FLOAT x, FLOAT y, FLOAT u, FLOAT v) {
  if (x == u && y == v) {
    return 1;
  }
  if (rim->count == rim->capacity) {
    size_t cap = rim->capacity ? rim->capacity * 2 : 32;
    if (cap > SIZE_MAX / sizeof *rim->edges) {
      return 0;
    }
    D2dRimEdge *edges = realloc(rim->edges, cap * sizeof *edges);
    if (!edges) {
      return 0;
    }
    rim->edges = edges;
    rim->capacity = cap;
  }
  D2dRimEdge e = {{x, y}, {u, v}, 0, 0};
  rim->edges[rim->count++] = e;
  return 1;
}

D2D_API int d2d_rim_horizontal(D2dRim *rim, FLOAT y, const FLOAT *above, int n,
                               const FLOAT *below, int k) {
  int i = 0, j = 0;
  FLOAT last = 0;
  while (i < n || j < k) {
    int upper = j == k || (i < n && above[i] < below[j]);
    FLOAT x = upper ? above[i] : below[j];
    if ((i ^ j) & 1) {
      if (!d2d_rim_add(rim, (i & 1) ? x : last, y, (i & 1) ? last : x, y)) {
        return 0;
      }
    }
    if (upper) {
      i++;
    } else {
      j++;
    }
    last = x;
  }
  return 1;
}

/* Index outgoing edges by their exact sink coordinates. Both signs of zero
 * denote the same vertex. The edge capacity is always a power of two. */
D2D_API size_t d2d_rim_bucket(D2D1_POINT_2F p, size_t capacity) {
  UINT32 x = 0, y = 0;
  if (p.x != 0) {
    memcpy(&x, &p.x, sizeof x);
  }
  if (p.y != 0) {
    memcpy(&y, &p.y, sizeof y);
  }
  UINT32 h = x * 2654435761u + y * 2246822519u;
  h ^= h >> 16;
  h *= 3266489917u;
  h ^= h >> 16;
  return h & (capacity - 1);
}

/* When loops touch at a single point, take the rightmost turn so the loops
 * remain separate. Build the complete polygon before calling a client sink. */
D2D_API HRESULT d2d_rim_emit(D2dRim *rim, ID2D1SimplifiedGeometrySink *sink) {
  D2dPolygon p = {0};
  HRESULT hr = E_OUTOFMEMORY;
  size_t *heads = calloc(rim->capacity, sizeof *heads);
  if (rim->count && !heads) {
    return hr;
  }
  for (size_t i = 0; i < rim->count; i++) {
    size_t bucket = d2d_rim_bucket(rim->edges[i].a, rim->capacity);
    rim->edges[i].next = heads[bucket];
    heads[bucket] = i + 1;
  }
  for (size_t i = 0; i < rim->count; i++) {
    D2dRimEdge *edge = rim->edges + i;
    if (edge->used) {
      continue;
    }
    D2D1_POINT_2F start = edge->a;
    if (!d2d_polygon_point(&p, &d2d_identity, start.x, start.y)) {
      goto done;
    }
    for (;;) {
      edge->used = 1;
      D2D1_POINT_2F v = edge->b;
      if (d2d_same_vertex(v, start)) {
        break;
      }
      double dx = v.x - edge->a.x, dy = v.y - edge->a.y;
      D2dRimEdge *next = NULL;
      double angle = -4;
      size_t link = heads[d2d_rim_bucket(v, rim->capacity)];
      while (link) {
        D2dRimEdge *e = rim->edges + (link - 1);
        link = e->next;
        if (e->used || !d2d_same_vertex(e->a, v)) {
          continue;
        }
        double ux = e->b.x - v.x, uy = e->b.y - v.y;
        double turn = atan2(dx * uy - dy * ux, dx * ux + dy * uy);
        if (turn > angle) {
          angle = turn;
          next = e;
        }
      }
      if (!next) {
        hr = E_FAIL;
        goto done;
      }
      if (angle != 0 && !d2d_polygon_point(&p, &d2d_identity, v.x, v.y)) {
        goto done;
      }
      edge = next;
    }
    if (!d2d_polygon_close(&p)) {
      goto done;
    }
  }
  d2d_emit(&p, sink);
  hr = S_OK;
done:
  free(heads);
  d2d_polygon_free(&p);
  return hr;
}

D2D_API void d2d_trapezoid(D2dEdge *l, D2dEdge *r, double y, double end,
                           ID2D1TessellationSink *t) {
  D2D1_POINT_2F v[] = {{d2d_edge_x(l, y), y},
                       {d2d_edge_x(r, y), y},
                       {d2d_edge_x(r, end), end},
                       {d2d_edge_x(l, end), end}};
  D2D1_TRIANGLE a = {v[0], v[1], v[2]}, b = {v[0], v[2], v[3]};
  if (v[0].x < v[1].x) {
    ID2D1TessellationSink_AddTriangles(t, &a, 1);
  }
  if (v[3].x < v[2].x) {
    ID2D1TessellationSink_AddTriangles(t, &b, 1);
  }
}

D2D_API HRESULT d2d_regions(ID2D1Geometry *g, ID2D1Geometry *other,
                            const D2D1_MATRIX_3X2_F *m, FLOAT tol,
                            D2D1_COMBINE_MODE mode, FLOAT *area,
                            D2D1_GEOMETRY_RELATION *relation,
                            ID2D1SimplifiedGeometrySink *s, ID2D1TessellationSink *t) {
  D2dPolygon a = {0}, b = {0};
  D2dEdge *edges = NULL, **active = NULL;
  D2dRim rim = {0};
  FLOAT *above = NULL, *below = NULL;
  int previous = 0;
  HRESULT hr = E_OUTOFMEMORY;
  if (!d2d_flatten(&a, (D2dGeometry *)g, other ? NULL : m, tol, 1) ||
      (other && !d2d_flatten(&b, (D2dGeometry *)other, m, tol, 1))) {
    goto done;
  }
  size_t count = (size_t)a.count + b.count + 1;
  edges = calloc(count, sizeof *edges);
  active = calloc(count, sizeof *active);
  if (!edges || !active) {
    goto done;
  }
  int n = d2d_edges(&b, 1, edges, d2d_edges(&a, 0, edges, 0));
  double total = 0, y = 1e300;
  int seen = 0;
  for (int i = 0; i < n; i++) {
    if (edges[i].y < y) {
      y = edges[i].y;
    }
  }
  if (s) {
    above = calloc(count, sizeof *above);
    below = calloc(count, 2 * sizeof *below);
    if (!above || !below) {
      goto done;
    }
  }
  while (y < 1e300) {
    double next = 1e300;
    int k = 0;
    for (int i = 0; i < n; i++) {
      D2dEdge *e = edges + i;
      if (e->y > y) {
        if (e->y < next) {
          next = e->y;
        }
        continue;
      }
      if (e->end <= y) {
        continue;
      }
      if (e->end < next) {
        next = e->end;
      }
      int j = k++;
      while (j) {
        D2dEdge *prev = active[j - 1];
        double d = d2d_edge_x(prev, y) - d2d_edge_x(e, y);
        if (d < -1e-10 || (fabs(d) <= 1e-10 && prev->slope <= e->slope)) {
          break;
        }
        active[j] = prev;
        j--;
      }
      active[j] = e;
    }
    for (int i = 1; i < k; i++) {
      D2dEdge *l = active[i - 1], *r = active[i];
      if (l->slope > r->slope) {
        double delta = d2d_edge_x(r, y) - d2d_edge_x(l, y);
        double cross = y + delta / (l->slope - r->slope);
        if (delta > 1e-10 && cross > y && cross < next) {
          next = cross;
        }
      }
    }
    int wind[2] = {0}, transitions = 0, selected = 0;
    double mid = (y + next) * .5;
    for (int i = 0; i < k; i++) {
      D2dEdge *l = active[i];
      wind[l->source] += l->dir;
      /* Coincident sides change the winding together. */
      if (i + 1 < k && d2d_edge_x(l, mid) == d2d_edge_x(active[i + 1], mid)) {
        continue;
      }
      int x = a.alternate ? wind[0] & 1 : wind[0] != 0,
          z = b.alternate ? wind[1] & 1 : wind[1] != 0;
      int inside = mode == D2D1_COMBINE_MODE_UNION       ? (x || z)
                   : mode == D2D1_COMBINE_MODE_INTERSECT ? (x && z)
                   : mode == D2D1_COMBINE_MODE_XOR       ? x != z
                                                         : x && !z;
      if (s && selected != inside) {
        FLOAT top = d2d_edge_x(l, y), bottom = d2d_edge_x(l, next);
        below[count + transitions] = bottom;
        below[transitions++] = top;
        if (inside ? !d2d_rim_add(&rim, bottom, next, top, y)
                   : !d2d_rim_add(&rim, top, y, bottom, next)) {
          goto done;
        }
        selected = inside;
      }
      if (i + 1 == k) {
        continue;
      }
      D2dEdge *r = active[i + 1];
      double width = d2d_edge_x(r, mid) - d2d_edge_x(l, mid);
      if (width <= 0) {
        continue;
      }
      seen |= 1 << (x + 2 * z);
      if (inside) {
        total += width * (next - y);
        if (t) {
          d2d_trapezoid(l, r, y, next, t);
        }
      }
    }
    if (s) {
      if (!d2d_rim_horizontal(&rim, y, above, previous, below, transitions)) {
        goto done;
      }
      previous = transitions;
      /* Retain the bottom endpoints for the next band. */
      for (int j = 0; j < transitions; j++) {
        above[j] = below[j + count];
      }
    }
    y = next;
  }
  if (area) {
    *area = (FLOAT)total;
  }
  if (relation) {
    *relation = !(seen & 8)   ? D2D1_GEOMETRY_RELATION_DISJOINT
                : !(seen & 4) ? D2D1_GEOMETRY_RELATION_CONTAINS
                : !(seen & 2) ? D2D1_GEOMETRY_RELATION_IS_CONTAINED
                              : D2D1_GEOMETRY_RELATION_OVERLAP;
  }
  hr = s ? d2d_rim_emit(&rim, s) : S_OK;
done:
  free(rim.edges);
  free(above);
  free(below);
  free(edges);
  free(active);
  d2d_polygon_free(&a);
  d2d_polygon_free(&b);
  return hr;
}

D2D_API HRESULT d2d_path_area(ID2D1Geometry *g, const D2D1_MATRIX_3X2_F *m, FLOAT tol,
                              FLOAT *a) {
  return a ? d2d_regions(g, NULL, m, tol, D2D1_COMBINE_MODE_UNION, a, NULL, NULL, NULL)
           : E_POINTER;
}

D2D_API HRESULT d2d_compare(ID2D1Geometry *g, ID2D1Geometry *b,
                            const D2D1_MATRIX_3X2_F *m, FLOAT tol,
                            D2D1_GEOMETRY_RELATION *r) {
  return b && r
             ? d2d_regions(g, b, m, tol, D2D1_COMBINE_MODE_UNION, NULL, r, NULL, NULL)
             : E_POINTER;
}

D2D_API HRESULT d2d_combine(ID2D1Geometry *g, ID2D1Geometry *b, D2D1_COMBINE_MODE mode,
                            const D2D1_MATRIX_3X2_F *m, FLOAT tol,
                            ID2D1SimplifiedGeometrySink *s) {
  return b && s ? d2d_regions(g, b, m, tol, mode, NULL, NULL, s, NULL) : E_POINTER;
}

D2D_API HRESULT d2d_boundary(ID2D1Geometry *g, const D2D1_MATRIX_3X2_F *m, FLOAT tol,
                             ID2D1SimplifiedGeometrySink *s) {
  return s ? d2d_regions(g, NULL, m, tol, D2D1_COMBINE_MODE_UNION, NULL, NULL, s, NULL)
           : E_POINTER;
}

D2D_API HRESULT d2d_tessellate(ID2D1Geometry *g, const D2D1_MATRIX_3X2_F *m, FLOAT tol,
                               ID2D1TessellationSink *t) {
  return t ? d2d_regions(g, NULL, m, tol, D2D1_COMBINE_MODE_UNION, NULL, NULL, NULL, t)
           : E_POINTER;
}
