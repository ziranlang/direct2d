/* Keep the original commands for Stream. Queries share the rasterizer's C99
 * contours and affine transforms; no host graphics library is required. */
enum { D2D_MOVE, D2D_END, D2D_LINE, D2D_QUAD, D2D_CUBIC, D2D_ARC };

typedef struct {
  int kind, mode;
  D2D1_PATH_SEGMENT flags;
  D2D1_POINT_2F point;
  D2D1_BEZIER_SEGMENT cubic;
  D2D1_QUADRATIC_BEZIER_SEGMENT quad;
  D2D1_ARC_SEGMENT arc;
} D2dCommand;

typedef struct D2dPath {
  D2dGeometry geometry;
  int state;
  D2D1_FILL_MODE mode;
  UINT32 figures, segments, sources;
  ID2D1Geometry **items;
  D2dCommand *cmd;
  size_t count, capacity;
} D2dPath;

/* Flags belong to the incoming edge. The first vertex carries the closing
 * edge flags and the figure's open/hollow bits. */
enum { D2D_OPEN = 4, D2D_HOLLOW = 8 };

D2D_API int d2d_mark(D2dPolygon *p, int from, int flags) {
  if (from >= p->count) {
    return 1;
  }
  if (p->flag_capacity < p->capacity) {
    BYTE *a = realloc(p->flags, (size_t)p->capacity);
    if (!a) {
      return 0;
    }
    p->flags = a;
    p->flag_capacity = p->capacity;
  }
  memset(p->flags + from, flags, p->count - from);
  return 1;
}

D2D_API D2D1_POINT_2F d2d_vertex(const D2dPolygon *p, int i) {
  D2D1_POINT_2F v = {(float)p->xy[i * 2], (float)p->xy[i * 2 + 1]};
  return v;
}

D2D_API int d2d_curve_steps(double size, double tol) {
  double n = ceil(sqrt(size / tol));
  return n > 4096 ? 4096 : n >= 2 ? (int)n : 2;
}

/* Solve the endpoint ellipse in unit-circle coordinates. If the requested
 * radii cannot span the chord, expand both by the same factor. */
D2D_API int d2d_flat_arc(D2dPolygon *p, const D2D1_MATRIX_3X2_F *m, D2D1_POINT_2F a,
                         D2D1_ARC_SEGMENT arc, double tol) {
  D2D1_POINT_2F b = arc.point;
  double rx = fabs(arc.size.width), ry = fabs(arc.size.height),
         phi = arc.rotationAngle * 0.017453292519943295, cs = cos(phi), sn = sin(phi),
         dx = (a.x - b.x) * .5, dy = (a.y - b.y) * .5;
  if (rx && ry && (dx || dy)) {
    double x = (cs * dx + sn * dy) / rx, y = (-sn * dx + cs * dy) / ry,
           r = x * x + y * y;
    if (r > 1) {
      double scale = sqrt(r);
      rx *= scale;
      ry *= scale;
      x /= scale;
      y /= scale;
      r = 1;
    }
    double k = sqrt((1 - r) / r) *
               ((arc.arcSize == D2D1_ARC_SIZE_LARGE) ==
                        (arc.sweepDirection == D2D1_SWEEP_DIRECTION_CLOCKWISE)
                    ? -1
                    : 1),
           cx = k * y, cy = -k * x, start = atan2(y - cy, x - cx),
           span = atan2(-y - cy, -x - cx) - start;
    if (arc.sweepDirection && span < 0) {
      span += 6.283185307179586;
    }
    if (!arc.sweepDirection && span > 0) {
      span -= 6.283185307179586;
    }
    int n = d2d_curve_steps(span * span * (rx + ry), tol);
    for (int i = 1; i < n; i++) {
      double t = start + span * i / n, u = rx * (cos(t) + cx), v = ry * (sin(t) + cy);
      if (!d2d_polygon_point(p, m, a.x - dx + cs * u - sn * v,
                             a.y - dy + sn * u + cs * v)) {
        return 0;
      }
    }
  }
  return d2d_polygon_point(p, m, b.x, b.y);
}

D2D_API int d2d_flat_curve(D2dPolygon *p, const D2D1_MATRIX_3X2_F *m, D2D1_POINT_2F a,
                           D2D1_POINT_2F b, D2D1_POINT_2F c, D2D1_POINT_2F d,
                           double tol) {
  double size = fabs(a.x - 2 * b.x + c.x) + fabs(a.y - 2 * b.y + c.y) +
                fabs(b.x - 2 * c.x + d.x) + fabs(b.y - 2 * c.y + d.y);
  int n = d2d_curve_steps(size, tol);
  for (int i = 1; i <= n; i++) {
    double t = (double)i / n, u = 1 - t;
    if (!d2d_polygon_point(p, m,
                           u * u * u * a.x + 3 * t * u * u * b.x + 3 * u * t * t * c.x +
                               t * t * t * d.x,
                           u * u * u * a.y + 3 * t * u * u * b.y + 3 * u * t * t * c.y +
                               t * t * t * d.y)) {
      return 0;
    }
  }
  return 1;
}

D2D_API int d2d_flatten(D2dPolygon *p, D2dGeometry *g, const D2D1_MATRIX_3X2_F *world,
                        double tolerance, int fill) {
  D2D1_MATRIX_3X2_F m = d2d_geometry_matrix(g, world);
  D2dPath *path = g->path;
  int first = p->count;
  if (!path) {
    return d2d_contour(p, &g->shape, &m, 0, 1) && d2d_mark(p, first, 0);
  }
  if (path->state != 2) {
    return 0;
  }
  for (UINT32 i = 0; i < path->sources; i++) {
    if (!d2d_flatten(p, (D2dGeometry *)path->items[i], &m, tolerance, fill)) {
      return 0;
    }
  }
  p->alternate = path->mode == D2D1_FILL_MODE_ALTERNATE;
  double scale = d2d_scale(&m),
         tol = (tolerance > 0 ? tolerance : .05) / (scale > 0 ? scale : 1);
  D2D1_POINT_2F prev = {0};
  int hollow = 0;
  for (size_t i = 0; i < path->count; i++) {
    D2dCommand *c = path->cmd + i;
    int from = p->count, ok = 1;
    if (c->kind == D2D_MOVE) {
      first = from;
      hollow = c->mode;
    }
    if (fill && hollow) {
      continue;
    }
    switch (c->kind) {
    case D2D_MOVE:
    case D2D_LINE:
      prev = c->point;
      ok = d2d_polygon_point(p, &m, prev.x, prev.y);
      break;
    case D2D_END:
      p->flags[first] = c->flags | (c->mode ? 0 : D2D_OPEN) | (hollow ? D2D_HOLLOW : 0);
      ok = d2d_polygon_close(p);
      break;
    case D2D_CUBIC:
      ok = d2d_flat_curve(p, &m, prev, c->cubic.point1, c->cubic.point2,
                          c->cubic.point3, tol);
      prev = c->cubic.point3;
      break;
    case D2D_QUAD: {
      D2D1_POINT_2F b = c->quad.point1, d = c->quad.point2,
                    u = {(prev.x + 2 * b.x) / 3, (prev.y + 2 * b.y) / 3},
                    v = {(d.x + 2 * b.x) / 3, (d.y + 2 * b.y) / 3};
      ok = d2d_flat_curve(p, &m, prev, u, v, d, tol);
      prev = d;
      break;
    }
    case D2D_ARC:
      ok = d2d_flat_arc(p, &m, prev, c->arc, tol);
      prev = c->arc.point;
      break;
    }
    if (!ok || !d2d_mark(p, from, c->flags)) {
      return 0;
    }
  }
  return 1;
}

D2D_API HRESULT d2d_measure(ID2D1Geometry *g, const D2D1_MATRIX_3X2_F *m, FLOAT tol,
                            FLOAT dist, D2D1_POINT_2F *at, D2D1_POINT_2F *tangent,
                            FLOAT *length) {
  D2dPolygon p = {0};
  if (!d2d_flatten(&p, (D2dGeometry *)g, m, tol, 0)) {
    d2d_polygon_free(&p);
    return D2DERR_WRONG_STATE;
  }
  double total = 0;
  int start = 0;
  if (at && p.count) {
    *at = d2d_vertex(&p, 0);
  }
  if (tangent) {
    tangent->x = tangent->y = 0;
  }
  for (int c = 0; c < p.contours; c++) {
    int end = p.ends[c];
    for (int i = start; i < end; i++) {
      int j = i + 1 < end ? i + 1 : start;
      if (p.flags[j] & D2D_OPEN) {
        continue;
      }
      double dx = p.xy[2 * j] - p.xy[2 * i], dy = p.xy[2 * j + 1] - p.xy[2 * i + 1],
             len = sqrt(dx * dx + dy * dy);
      if (!len) {
        continue;
      }
      double t = (dist - total) / len;
      t = t < 0 ? 0 : t > 1 ? 1 : t;
      if (at) {
        at->x = p.xy[2 * i] + dx * t;
        at->y = p.xy[2 * i + 1] + dy * t;
      }
      if (tangent) {
        tangent->x = dx / len;
        tangent->y = dy / len;
      }
      total += len;
      if (!length && total >= dist) {
        goto done;
      }
    }
    start = end;
  }
done:
  if (length) {
    *length = total;
  }
  d2d_polygon_free(&p);
  return S_OK;
}

D2D_API HRESULT d2d_point_at(ID2D1Geometry *g, FLOAT d, const D2D1_MATRIX_3X2_F *m,
                             FLOAT tol, D2D1_POINT_2F *a, D2D1_POINT_2F *t) {
  return d2d_measure(g, m, tol, d, a, t, NULL);
}

D2D_API int d2d_path_polygon(D2dPolygon *out, D2dGeometry *g,
                             const D2D1_MATRIX_3X2_F *m, double width, double tol) {
  if (!width) {
    return d2d_flatten(out, g, m, tol, 1);
  }
  /* Preserve primitive joins and the reverse winding of the inside edge. */
  if (!g->path && !g->local) {
    return d2d_outline(out, &g->shape, m ? m : &d2d_identity, 1, width, 1);
  }
  D2dPolygon p = {0};
  int ok = d2d_flatten(&p, g, NULL, tol, 0), start = 0;
  if (!m) {
    m = &d2d_identity;
  }
  for (int c = 0; ok && c < p.contours; c++) {
    int end = p.ends[c];
    for (int i = start; ok && i < end; i++) {
      int j = i + 1 < end ? i + 1 : start;
      if (p.flags[j] & (D2D_OPEN | D2D1_PATH_SEGMENT_FORCE_UNSTROKED)) {
        continue;
      }
      D2dShape line = {D2D_SHAPE_LINE,
                       p.xy[2 * i],
                       p.xy[2 * i + 1],
                       p.xy[2 * j],
                       p.xy[2 * j + 1],
                       0,
                       0};
      ok = d2d_outline(out, &line, m, 1, width, 1);
    }
    start = end;
  }
  d2d_polygon_free(&p);
  return ok;
}

D2D_API HRESULT d2d_path_bounds(ID2D1Geometry *g, const D2D1_MATRIX_3X2_F *m,
                                FLOAT width, D2D1_RECT_F *out) {
  if (!out) {
    return E_POINTER;
  }
  D2dPolygon p = {0};
  int ok = width ? d2d_path_polygon(&p, (D2dGeometry *)g, m, width, .01)
                 : d2d_flatten(&p, (D2dGeometry *)g, m, .001, 0);
  if (!ok) {
    d2d_polygon_free(&p);
    return D2DERR_WRONG_STATE;
  }
  out->left = out->top = 3.402823466e38f;
  out->right = out->bottom = -out->left;
  for (int i = 0; i < p.count; i++) {
    D2D1_POINT_2F v = d2d_vertex(&p, i);
    if (v.x < out->left) {
      out->left = v.x;
    }
    if (v.x > out->right) {
      out->right = v.x;
    }
    if (v.y < out->top) {
      out->top = v.y;
    }
    if (v.y > out->bottom) {
      out->bottom = v.y;
    }
  }
  d2d_polygon_free(&p);
  return S_OK;
}

D2D_API HRESULT d2d_wide_bounds(ID2D1Geometry *g, FLOAT w, ID2D1StrokeStyle *s,
                                const D2D1_MATRIX_3X2_F *m, FLOAT tol, D2D1_RECT_F *r) {
  (void)tol;
  if (s) {
    return E_NOTIMPL;
  }
  return d2d_path_bounds(g, m, w, r);
}

D2D_API HRESULT d2d_path_hit(ID2D1Geometry *g, const D2D1_MATRIX_3X2_F *m,
                             D2D1_POINT_2F v, FLOAT w, FLOAT tol, BOOL *out) {
  if (!out) {
    return E_POINTER;
  }
  D2dPolygon p = {0};
  if (!d2d_path_polygon(&p, (D2dGeometry *)g, m, w, tol)) {
    d2d_polygon_free(&p);
    return D2DERR_WRONG_STATE;
  }
  if (tol <= 0) {
    tol = .25f;
  }
  *out = d2d_winding(&p, v.x, v.y) != 0 || d2d_edge_distance(&p, v.x, v.y) <= tol * tol;
  d2d_polygon_free(&p);
  return S_OK;
}

D2D_API void d2d_emit(const D2dPolygon *p, ID2D1SimplifiedGeometrySink *s) {
  ID2D1SimplifiedGeometrySink_SetFillMode(s, p->alternate ? D2D1_FILL_MODE_ALTERNATE
                                                          : D2D1_FILL_MODE_WINDING);
  int start = 0;
  for (int c = 0; c < p->contours; c++) {
    int end = p->ends[c], flags = p->flags ? p->flags[start] : 0;
    D2D1_POINT_2F v = d2d_vertex(p, start);
    ID2D1SimplifiedGeometrySink_BeginFigure(
        s, v,
        (flags & D2D_HOLLOW) ? D2D1_FIGURE_BEGIN_HOLLOW : D2D1_FIGURE_BEGIN_FILLED);
    for (int i = start + 1; i < end; i++) {
      v = d2d_vertex(p, i);
      ID2D1SimplifiedGeometrySink_SetSegmentFlags(s, p->flags ? p->flags[i] : 0);
      ID2D1SimplifiedGeometrySink_AddLines(s, &v, 1);
    }
    ID2D1SimplifiedGeometrySink_SetSegmentFlags(s, flags & 3);
    ID2D1SimplifiedGeometrySink_EndFigure(
        s, (flags & D2D_OPEN) ? D2D1_FIGURE_END_OPEN : D2D1_FIGURE_END_CLOSED);
    start = end;
  }
}

D2D_API HRESULT d2d_simplify(ID2D1Geometry *g,
                             D2D1_GEOMETRY_SIMPLIFICATION_OPTION option,
                             const D2D1_MATRIX_3X2_F *m, FLOAT tol,
                             ID2D1SimplifiedGeometrySink *s) {
  if (!s) {
    return E_POINTER;
  }
  if (option > D2D1_GEOMETRY_SIMPLIFICATION_OPTION_LINES) {
    return E_INVALIDARG;
  }
  D2dPolygon p = {0};
  int ok = d2d_flatten(&p, (D2dGeometry *)g, m, tol, 0);
  if (ok) {
    d2d_emit(&p, s);
  }
  d2d_polygon_free(&p);
  return ok ? S_OK : D2DERR_WRONG_STATE;
}

D2D_API HRESULT d2d_widen(ID2D1Geometry *g, FLOAT w, ID2D1StrokeStyle *style,
                          const D2D1_MATRIX_3X2_F *m, FLOAT tol,
                          ID2D1SimplifiedGeometrySink *s) {
  if (style) {
    return E_NOTIMPL;
  }
  if (!s) {
    return E_POINTER;
  }
  D2dPolygon p = {0};
  int ok = d2d_path_polygon(&p, (D2dGeometry *)g, m, w, tol);
  if (ok) {
    d2d_emit(&p, s);
  }
  d2d_polygon_free(&p);
  return ok ? S_OK : E_OUTOFMEMORY;
}

#include "path_regions.h"
