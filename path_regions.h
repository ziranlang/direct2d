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

D2D_API void d2d_trapezoid(D2dEdge *l, D2dEdge *r, double y, double end,
                           ID2D1SimplifiedGeometrySink *s, ID2D1TessellationSink *t) {
  D2D1_POINT_2F v[] = {{d2d_edge_x(l, y), y},
                       {d2d_edge_x(r, y), y},
                       {d2d_edge_x(r, end), end},
                       {d2d_edge_x(l, end), end}};
  if (s) {
    ID2D1SimplifiedGeometrySink_BeginFigure(s, v[0], D2D1_FIGURE_BEGIN_FILLED);
    ID2D1SimplifiedGeometrySink_AddLines(s, v + 1, 3);
    ID2D1SimplifiedGeometrySink_EndFigure(s, D2D1_FIGURE_END_CLOSED);
  }
  if (t) {
    D2D1_TRIANGLE a = {v[0], v[1], v[2]}, b = {v[0], v[2], v[3]};
    if (v[0].x < v[1].x) {
      ID2D1TessellationSink_AddTriangles(t, &a, 1);
    }
    if (v[3].x < v[2].x) {
      ID2D1TessellationSink_AddTriangles(t, &b, 1);
    }
  }
}

D2D_API HRESULT d2d_regions(ID2D1Geometry *g, ID2D1Geometry *other,
                            const D2D1_MATRIX_3X2_F *m, FLOAT tol,
                            D2D1_COMBINE_MODE mode, FLOAT *area,
                            D2D1_GEOMETRY_RELATION *relation,
                            ID2D1SimplifiedGeometrySink *s, ID2D1TessellationSink *t) {
  D2dPolygon a = {0}, b = {0};
  D2dEdge *edges = NULL, **active = NULL;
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
    ID2D1SimplifiedGeometrySink_SetFillMode(s, D2D1_FILL_MODE_WINDING);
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
    int wind[2] = {0};
    double mid = (y + next) * .5;
    for (int i = 1; i < k; i++) {
      D2dEdge *l = active[i - 1], *r = active[i];
      wind[l->source] += l->dir;
      int x = a.alternate ? wind[0] & 1 : wind[0] != 0,
          z = b.alternate ? wind[1] & 1 : wind[1] != 0;
      double width = d2d_edge_x(r, mid) - d2d_edge_x(l, mid);
      if (width <= 0) {
        continue;
      }
      seen |= 1 << (x + 2 * z);
      if (mode == D2D1_COMBINE_MODE_UNION       ? (x || z)
          : mode == D2D1_COMBINE_MODE_INTERSECT ? (x && z)
          : mode == D2D1_COMBINE_MODE_XOR       ? x != z
                                                : x && !z) {
        total += width * (next - y);
        if (s || t) {
          d2d_trapezoid(l, r, y, next, s, t);
        }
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
  hr = S_OK;
done:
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
