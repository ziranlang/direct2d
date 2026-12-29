/* Portable Direct2D 1.0 subset rendering into WIC memory bitmaps.
 * Declarations follow the Microsoft documentation; the rasterizer is
 * original. Coordinates are device-independent pixels (1/96 inch). */
#ifndef ZIRAN_DIRECT2D_PORTABLE_H
#define ZIRAN_DIRECT2D_PORTABLE_H

#include "com.h"
#include "wic.h"
#include "dwrite_portable.h"

typedef UINT64 D2D1_TAG;

typedef D2D1_POINT_2F D2D_POINT_2F;

typedef struct {
  FLOAT width, height;
} D2D1_SIZE_F;

typedef struct {
  UINT32 width, height;
} D2D1_SIZE_U;

typedef struct {
  FLOAT left, top, right, bottom;
} D2D1_RECT_F;

typedef D2D1_RECT_F D2D_RECT_F;

typedef struct {
  FLOAT r, g, b, a;
} D2D1_COLOR_F;

typedef struct {
  FLOAT _11, _12, _21, _22, _31, _32;
} D2D1_MATRIX_3X2_F;

typedef D2D1_MATRIX_3X2_F D2D_MATRIX_3X2_F;

typedef struct {
  D2D1_RECT_F rect;
  FLOAT radiusX, radiusY;
} D2D1_ROUNDED_RECT;

typedef struct {
  D2D1_POINT_2F point;
  FLOAT radiusX, radiusY;
} D2D1_ELLIPSE;

typedef enum {
  D2D1_FACTORY_TYPE_SINGLE_THREADED = 0,
  D2D1_FACTORY_TYPE_MULTI_THREADED = 1
} D2D1_FACTORY_TYPE;

typedef enum {
  D2D1_DEBUG_LEVEL_NONE = 0,
  D2D1_DEBUG_LEVEL_ERROR = 1,
  D2D1_DEBUG_LEVEL_WARNING = 2,
  D2D1_DEBUG_LEVEL_INFORMATION = 3
} D2D1_DEBUG_LEVEL;

typedef struct {
  D2D1_DEBUG_LEVEL debugLevel;
} D2D1_FACTORY_OPTIONS;

typedef enum {
  D2D1_ANTIALIAS_MODE_PER_PRIMITIVE = 0,
  D2D1_ANTIALIAS_MODE_ALIASED = 1
} D2D1_ANTIALIAS_MODE;

typedef enum {
  D2D1_TEXT_ANTIALIAS_MODE_DEFAULT = 0,
  D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE = 1,
  D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE = 2,
  D2D1_TEXT_ANTIALIAS_MODE_ALIASED = 3
} D2D1_TEXT_ANTIALIAS_MODE;

typedef enum { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_B8G8R8A8_UNORM = 87 } DXGI_FORMAT;

typedef enum {
  D2D1_ALPHA_MODE_UNKNOWN = 0,
  D2D1_ALPHA_MODE_PREMULTIPLIED = 1,
  D2D1_ALPHA_MODE_STRAIGHT = 2,
  D2D1_ALPHA_MODE_IGNORE = 3
} D2D1_ALPHA_MODE;

typedef struct {
  DXGI_FORMAT format;
  D2D1_ALPHA_MODE alphaMode;
} D2D1_PIXEL_FORMAT;

typedef enum {
  D2D1_RENDER_TARGET_TYPE_DEFAULT = 0,
  D2D1_RENDER_TARGET_TYPE_SOFTWARE = 1,
  D2D1_RENDER_TARGET_TYPE_HARDWARE = 2
} D2D1_RENDER_TARGET_TYPE;

typedef enum { D2D1_RENDER_TARGET_USAGE_NONE = 0 } D2D1_RENDER_TARGET_USAGE;

typedef enum { D2D1_FEATURE_LEVEL_DEFAULT = 0 } D2D1_FEATURE_LEVEL;

typedef struct {
  D2D1_RENDER_TARGET_TYPE type;
  D2D1_PIXEL_FORMAT pixelFormat;
  FLOAT dpiX, dpiY;
  D2D1_RENDER_TARGET_USAGE usage;
  D2D1_FEATURE_LEVEL minLevel;
} D2D1_RENDER_TARGET_PROPERTIES;

typedef struct {
  FLOAT opacity;
  D2D1_MATRIX_3X2_F transform;
} D2D1_BRUSH_PROPERTIES;

#define D2DERR_WRONG_STATE ((HRESULT)0x88990001)
#define D2DERR_WRONG_FACTORY ((HRESULT)0x88990012)
#define D2DERR_LAYER_ALREADY_IN_USE ((HRESULT)0x88990013)
#define D2DERR_PUSH_POP_UNBALANCED ((HRESULT)0x88990016)
#define D2DERR_NOT_INITIALIZED ((HRESULT)0x88990002)
#define D2D1_DEFAULT_FLATTENING_TOLERANCE (0.25f)

static const IID IID_ID2D1Resource = {
    0x2cd90691, 0x12e2, 0x11dc, {0x9f, 0xed, 0x00, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID IID_ID2D1Brush = {
    0x2cd906a8, 0x12e2, 0x11dc, {0x9f, 0xed, 0x00, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID IID_ID2D1SolidColorBrush = {
    0x2cd906a9, 0x12e2, 0x11dc, {0x9f, 0xed, 0x00, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID IID_ID2D1Geometry = {
    0x2cd906a1, 0x12e2, 0x11dc, {0x9f, 0xed, 0x00, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID IID_ID2D1TransformedGeometry = {
    0x2cd906bb, 0x12e2, 0x11dc, {0x9f, 0xed, 0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID IID_ID2D1RectangleGeometry = {
    0x2cd906a2, 0x12e2, 0x11dc, {0x9f, 0xed, 0x00, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID IID_ID2D1RoundedRectangleGeometry = {
    0x2cd906a3, 0x12e2, 0x11dc, {0x9f, 0xed, 0x00, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID IID_ID2D1EllipseGeometry = {
    0x2cd906a4, 0x12e2, 0x11dc, {0x9f, 0xed, 0x00, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID IID_ID2D1RenderTarget = {
    0x2cd90694, 0x12e2, 0x11dc, {0x9f, 0xed, 0x00, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID IID_ID2D1Factory = {
    0x06152247, 0x6f50, 0x465a, {0x92, 0x45, 0x11, 0x8b, 0xfd, 0x3b, 0x60, 0x07}};

typedef struct ID2D1Factory ID2D1Factory;
typedef struct ID2D1Resource ID2D1Resource;
typedef struct ID2D1Brush ID2D1Brush;
typedef struct ID2D1SolidColorBrush ID2D1SolidColorBrush;
typedef struct ID2D1Geometry ID2D1Geometry;
typedef struct ID2D1RectangleGeometry ID2D1RectangleGeometry;
typedef struct ID2D1RoundedRectangleGeometry ID2D1RoundedRectangleGeometry;
typedef struct ID2D1EllipseGeometry ID2D1EllipseGeometry;
typedef struct ID2D1RenderTarget ID2D1RenderTarget;
typedef struct ID2D1StrokeStyle ID2D1StrokeStyle;
#include "d2d1_types.h"

/* ---- matrices ---------------------------------------------------------- */

static const D2D1_MATRIX_3X2_F d2d_identity = {1, 0, 0, 1, 0, 0};

D2D_API D2D1_MATRIX_3X2_F d2d_multiply(const D2D1_MATRIX_3X2_F *a,
                                       const D2D1_MATRIX_3X2_F *b) {
  /* A then B, in row-vector convention. */
  D2D1_MATRIX_3X2_F m = {a->_11 * b->_11 + a->_12 * b->_21,
                         a->_11 * b->_12 + a->_12 * b->_22,
                         a->_21 * b->_11 + a->_22 * b->_21,
                         a->_21 * b->_12 + a->_22 * b->_22,
                         a->_31 * b->_11 + a->_32 * b->_21 + b->_31,
                         a->_31 * b->_12 + a->_32 * b->_22 + b->_32};
  return m;
}

D2D_API void d2d_apply(const D2D1_MATRIX_3X2_F *m, double x, double y, double *ox,
                       double *oy) {
  *ox = x * m->_11 + y * m->_21 + m->_31;
  *oy = x * m->_12 + y * m->_22 + m->_32;
}

D2D_API void D2D1MakeRotateMatrix(FLOAT angle, D2D1_POINT_2F center,
                                  D2D1_MATRIX_3X2_F *matrix) {
  double r = angle * 3.14159265358979323846 / 180.0, c = cos(r), s = sin(r);
  matrix->_11 = (FLOAT)c;
  matrix->_12 = (FLOAT)s;
  matrix->_21 = (FLOAT)-s;
  matrix->_22 = (FLOAT)c;
  matrix->_31 = (FLOAT)(center.x - center.x * c + center.y * s);
  matrix->_32 = (FLOAT)(center.y - center.x * s - center.y * c);
}

D2D_API void D2D1MakeSkewMatrix(FLOAT angleX, FLOAT angleY, D2D1_POINT_2F center,
                                D2D1_MATRIX_3X2_F *matrix) {
  double tx = tan(angleX * 3.14159265358979323846 / 180.0);
  double ty = tan(angleY * 3.14159265358979323846 / 180.0);
  matrix->_11 = 1;
  matrix->_12 = (FLOAT)ty;
  matrix->_21 = (FLOAT)tx;
  matrix->_22 = 1;
  matrix->_31 = (FLOAT)(-center.y * tx);
  matrix->_32 = (FLOAT)(-center.x * ty);
}

D2D_API BOOL D2D1IsMatrixInvertible(const D2D1_MATRIX_3X2_F *m) {
  double det = (double)m->_11 * m->_22 - (double)m->_12 * m->_21;
  return det != 0 && isfinite(det);
}

D2D_API BOOL D2D1InvertMatrix(D2D1_MATRIX_3X2_F *m) {
  double det = (double)m->_11 * m->_22 - (double)m->_12 * m->_21;
  if (det == 0 || !isfinite(det)) {
    return FALSE;
  }
  D2D1_MATRIX_3X2_F r;
  r._11 = (FLOAT)(m->_22 / det);
  r._12 = (FLOAT)(-m->_12 / det);
  r._21 = (FLOAT)(-m->_21 / det);
  r._22 = (FLOAT)(m->_11 / det);
  r._31 = (FLOAT)(((double)m->_21 * m->_32 - (double)m->_22 * m->_31) / det);
  r._32 = (FLOAT)(((double)m->_12 * m->_31 - (double)m->_11 * m->_32) / det);
  *m = r;
  return TRUE;
}

/* ---- shapes and polygons ------------------------------------------------ */

enum {
  D2D_SHAPE_RECT = 1,
  D2D_SHAPE_ROUNDED = 2,
  D2D_SHAPE_ELLIPSE = 3,
  D2D_SHAPE_LINE = 4
};

typedef struct {
  int kind;
  double x0, y0, x1, y1, rx, ry; /* box (or line ends) and corner radii */
} D2dShape;

typedef struct {
  double *xy;
  int count, capacity;
  int *ends; /* exclusive end index of each closed contour */
  int contours, contour_capacity;
  int alternate;
  BYTE *flags;
  int flag_capacity;
} D2dPolygon;

D2D_API void d2d_polygon_free(D2dPolygon *p) {
  free(p->xy);
  free(p->ends);
  free(p->flags);
  memset(p, 0, sizeof *p);
}

D2D_API int d2d_polygon_point(D2dPolygon *p, const D2D1_MATRIX_3X2_F *m, double x,
                              double y) {
  if (p->count == p->capacity) {
    int capacity = p->capacity ? p->capacity * 2 : 64;
    double *xy = (double *)realloc(p->xy, sizeof(double) * 2 * (size_t)capacity);
    if (!xy) {
      return 0;
    }
    p->xy = xy;
    p->capacity = capacity;
  }
  d2d_apply(m, x, y, &p->xy[2 * p->count], &p->xy[2 * p->count + 1]);
  p->count++;
  return 1;
}

D2D_API int d2d_polygon_close(D2dPolygon *p) {
  if (p->contours == p->contour_capacity) {
    int capacity = p->contour_capacity ? p->contour_capacity * 2 : 4;
    int *ends = (int *)realloc(p->ends, sizeof(int) * (size_t)capacity);
    if (!ends) {
      return 0;
    }
    p->ends = ends;
    p->contour_capacity = capacity;
  }
  p->ends[p->contours++] = p->count;
  return 1;
}

/* Segments for a quarter arc of radius R device pixels. */
D2D_API int d2d_arc_steps(double r) {
  int n = (int)ceil(sqrt(r > 0 ? r : 0) * 2.5);
  return n < 2 ? 2 : n > 64 ? 64 : n;
}

D2D_API double d2d_scale(const D2D1_MATRIX_3X2_F *m) {
  double a = sqrt((double)m->_11 * m->_11 + (double)m->_12 * m->_12);
  double b = sqrt((double)m->_21 * m->_21 + (double)m->_22 * m->_22);
  return a > b ? a : b;
}

/* Appends one closed contour, clockwise on screen, or counter-clockwise when
 * REVERSE is set. Rounded corners and ellipses are flattened. */
D2D_API int d2d_contour(D2dPolygon *p, const D2dShape *s, const D2D1_MATRIX_3X2_F *m,
                        int reverse, int fine) {
  double w = s->x1 - s->x0, h = s->y1 - s->y0;
  double rx = s->rx, ry = s->ry;
  if (s->kind == D2D_SHAPE_RECT || rx <= 0 || ry <= 0) {
    rx = ry = 0;
  }
  if (s->kind == D2D_SHAPE_ELLIPSE) {
    rx = w / 2;
    ry = h / 2;
  }
  rx = rx > w / 2 ? w / 2 : rx;
  ry = ry > h / 2 ? h / 2 : ry;
  int steps = 0;
  if (rx > 0 && ry > 0) {
    steps = fine ? 256 : d2d_arc_steps((rx > ry ? rx : ry) * d2d_scale(m));
  }
  /* Corner centres in clockwise order: top-right, bottom-right, bottom-left,
   * top-left; each arc sweeps 90 degrees. */
  double cx[4] = {s->x1 - rx, s->x1 - rx, s->x0 + rx, s->x0 + rx};
  double cy[4] = {s->y0 + ry, s->y1 - ry, s->y1 - ry, s->y0 + ry};
  int first = p->count;
  for (int corner = 0; corner < 4; corner++) {
    double start = (corner - 1) * 3.14159265358979323846 / 2;
    for (int i = 0; i <= steps; i++) {
      if (steps && i == steps && s->kind == D2D_SHAPE_ELLIPSE) {
        break; /* the next arc starts at the same point */
      }
      double a = start + (steps ? (3.14159265358979323846 / 2) * i / steps : 0);
      double x = cx[corner] + rx * cos(a), y = cy[corner] + ry * sin(a);
      if (!steps) {
        x = corner == 0 || corner == 1 ? s->x1 : s->x0;
        y = corner == 1 || corner == 2 ? s->y1 : s->y0;
      }
      if (!d2d_polygon_point(p, m, x, y)) {
        return 0;
      }
    }
  }
  if (reverse) {
    for (int a = first, b = p->count - 1; a < b; a++, b--) {
      double tx = p->xy[2 * a], ty = p->xy[2 * a + 1];
      p->xy[2 * a] = p->xy[2 * b];
      p->xy[2 * a + 1] = p->xy[2 * b + 1];
      p->xy[2 * b] = tx;
      p->xy[2 * b + 1] = ty;
    }
  }
  return d2d_polygon_close(p);
}

/* Fill outline of SHAPE, or its stroke of WIDTH when STROKE is set. Strokes of
 * closed shapes are the ring between the shape grown and shrunk by half the
 * width, with miter corners for rectangles; lines get flat caps. */
D2D_API int d2d_outline(D2dPolygon *p, const D2dShape *s, const D2D1_MATRIX_3X2_F *m,
                        int stroke, double width, int fine) {
  double half = width / 2;
  if (s->kind == D2D_SHAPE_LINE) {
    double dx = s->x1 - s->x0, dy = s->y1 - s->y0, length = sqrt(dx * dx + dy * dy);
    if (length == 0) {
      return 1;
    }
    double nx = -dy / length * half, ny = dx / length * half;
    return d2d_polygon_point(p, m, s->x0 + nx, s->y0 + ny) &&
           d2d_polygon_point(p, m, s->x1 + nx, s->y1 + ny) &&
           d2d_polygon_point(p, m, s->x1 - nx, s->y1 - ny) &&
           d2d_polygon_point(p, m, s->x0 - nx, s->y0 - ny) && d2d_polygon_close(p);
  }
  if (!stroke) {
    return d2d_contour(p, s, m, 0, fine);
  }
  D2dShape outer = *s, inner = *s;
  outer.x0 -= half;
  outer.y0 -= half;
  outer.x1 += half;
  outer.y1 += half;
  inner.x0 += half;
  inner.y0 += half;
  inner.x1 -= half;
  inner.y1 -= half;
  if (s->kind == D2D_SHAPE_ROUNDED && s->rx > 0 && s->ry > 0) {
    outer.rx += half;
    outer.ry += half;
    inner.rx = s->rx - half > 0 ? s->rx - half : 0;
    inner.ry = s->ry - half > 0 ? s->ry - half : 0;
  }
  if (!d2d_contour(p, &outer, m, 0, fine)) {
    return 0;
  }
  if (inner.x1 > inner.x0 && inner.y1 > inner.y0) {
    return d2d_contour(p, &inner, m, 1, fine);
  }
  return 1;
}

D2D_API int d2d_winding(const D2dPolygon *p, double x, double y) {
  int winding = 0, start = 0;
  for (int c = 0; c < p->contours; c++) {
    int end = p->ends[c];
    for (int i = start; i < end; i++) {
      int j = i + 1 < end ? i + 1 : start;
      double ax = p->xy[2 * i], ay = p->xy[2 * i + 1];
      double bx = p->xy[2 * j], by = p->xy[2 * j + 1];
      if ((ay <= y) != (by <= y)) {
        double t = (y - ay) / (by - ay);
        if (ax + t * (bx - ax) > x) {
          winding += by > ay ? 1 : -1;
        }
      }
    }
    start = end;
  }
  return p->alternate ? winding & 1 : winding;
}

/* Squared distance from (x, y) to the polygon's edges. */
D2D_API double d2d_edge_distance(const D2dPolygon *p, double x, double y) {
  double best = 1e300;
  int start = 0;
  for (int c = 0; c < p->contours; c++) {
    int end = p->ends[c];
    for (int i = start; i < end; i++) {
      int j = i + 1 < end ? i + 1 : start;
      double ax = p->xy[2 * i], ay = p->xy[2 * i + 1];
      double dx = p->xy[2 * j] - ax, dy = p->xy[2 * j + 1] - ay;
      double t = dx || dy ? ((x - ax) * dx + (y - ay) * dy) / (dx * dx + dy * dy) : 0;
      t = t < 0 ? 0 : t > 1 ? 1 : t;
      double ex = ax + t * dx - x, ey = ay + t * dy - y;
      double d = ex * ex + ey * ey;
      best = d < best ? d : best;
    }
    start = end;
  }
  return best;
}

/* ---- rasterizer --------------------------------------------------------- */

enum { D2D_SUBSAMPLES = 5 };

typedef struct {
  double x0, y0, x1, y1; /* device clip, fractional */
} D2dClip;

/* Fraction of the pixel square [x, x+1) covered by [a, b). */
D2D_API double d2d_span(double a, double b, int x) {
  double l = a > x ? a : x, r = b < x + 1 ? b : x + 1;
  return r > l ? r - l : 0;
}

D2D_API double d2d_clip_coverage(const D2dClip *c, int x, int y, int aliased) {
  if (aliased) {
    double px = x + 0.5, py = y + 0.5;
    return px >= c->x0 && px < c->x1 && py >= c->y0 && py < c->y1;
  }
  return d2d_span(c->x0, c->x1, x) * d2d_span(c->y0, c->y1, y);
}

D2D_API void d2d_blend(BYTE *px, const double *premultiplied, double coverage) {
  /* Premultiplied source-over in BGRA byte order. */
  double a = premultiplied[3] * coverage;
  if (a <= 0) {
    return;
  }
  for (int i = 0; i < 4; i++) {
    double src = premultiplied[i] * coverage * 255.0;
    double v = src + px[i] * (1 - a);
    px[i] = (BYTE)(v < 0 ? 0 : v > 255 ? 255 : v + 0.5);
  }
}

typedef struct {
  BYTE *pixels;
  int width, height, stride;
} D2dSurface;

typedef struct {
  ID2D1Brush *brush;
  D2D1_MATRIX_3X2_F inverse;
  double solid[4];
} D2dPaint;

D2D_API void d2d_sample_brush(const D2dPaint *, int, int, double *);

D2D_API void d2d_pack_bgra(BYTE *pixel, const double *color) {
  for (int i = 0; i < 4; i++) {
    double v = color[i] * 255;
    pixel[i] = (BYTE)(v < 0 ? 0 : v > 255 ? 255 : v + 0.5);
  }
}

/* Scan each contour with the polygon's winding or alternate fill rule. */
D2D_API int d2d_fill_polygon(const D2dSurface *s, const D2dPolygon *p,
                             const D2dPaint *paint, const D2dClip *clip, int aliased) {
  if (!p->count || clip->x0 >= clip->x1 || clip->y0 >= clip->y1) {
    return 1;
  }
  double top = 1e300, bottom = -1e300;
  for (int i = 0; i < p->count; i++) {
    double y = p->xy[2 * i + 1];
    top = y < top ? y : top;
    bottom = y > bottom ? y : bottom;
  }
  if (bottom <= clip->y0 || top >= clip->y1) {
    return 1;
  }
  int y0 = (int)floor(top > clip->y0 ? top : clip->y0);
  int y1 = (int)ceil(bottom < clip->y1 ? bottom : clip->y1);
  y0 = y0 < 0 ? 0 : y0;
  y1 = y1 > s->height ? s->height : y1;
  if (y0 >= y1) {
    return 1;
  }
  /* Aliased spans have binary coverage. With a whole-pixel clip and an
   * opaque solid, every selected pixel is replaced exactly once. */
  int replace = aliased && !paint->brush && paint->solid[3] == 1 &&
                clip->x0 == floor(clip->x0) && clip->x1 == floor(clip->x1) &&
                clip->y0 == floor(clip->y0) && clip->y1 == floor(clip->y1);
  BYTE pixel[4];
  if (replace) {
    d2d_pack_bgra(pixel, paint->solid);
  }
  double *cover =
      replace ? NULL : (double *)calloc((size_t)s->width + 2, sizeof(double));
  double *hits = (double *)malloc(sizeof(double) * (size_t)p->count);
  int *dirs = (int *)malloc(sizeof(int) * (size_t)p->count);
  if ((!replace && !cover) || !hits || !dirs) {
    free(cover);
    free(hits);
    free(dirs);
    return 0;
  }
  int samples = aliased ? 1 : D2D_SUBSAMPLES;
  for (int y = y0; y < y1; y++) {
    int touched = 0, left = s->width, right = 0;
    for (int sub = 0; sub < samples; sub++) {
      double sy = y + (sub + 0.5) / samples;
      int n = 0, start = 0;
      for (int c = 0; c < p->contours; c++) {
        int end = p->ends[c];
        for (int i = start; i < end; i++) {
          int j = i + 1 < end ? i + 1 : start;
          double ay = p->xy[2 * i + 1], by = p->xy[2 * j + 1];
          if ((ay <= sy) != (by <= sy)) {
            double ax = p->xy[2 * i], bx = p->xy[2 * j];
            hits[n] = ax + (sy - ay) / (by - ay) * (bx - ax);
            dirs[n++] = by > ay ? 1 : -1;
          }
        }
        start = end;
      }
      for (int i = 1; i < n; i++) { /* insertion sort: few crossings per row */
        double h = hits[i];
        int d = dirs[i], k = i - 1;
        while (k >= 0 && hits[k] > h) {
          hits[k + 1] = hits[k];
          dirs[k + 1] = dirs[k];
          k--;
        }
        hits[k + 1] = h;
        dirs[k + 1] = d;
      }
      int winding = 0;
      for (int i = 0; i + 1 < n; i++) {
        winding += dirs[i];
        if (p->alternate ? !(winding & 1) : !winding) {
          continue;
        }
        double a = hits[i], b = hits[i + 1];
        if (replace) {
          /* Intersect in device space before converting off-surface edges
           * to integer coordinates. A span includes its left centre only. */
          if (a < clip->x0) {
            a = clip->x0;
          }
          if (b > clip->x1) {
            b = clip->x1;
          }
          if (!(a < b)) {
            continue;
          }
          int start_x = (int)ceil(a - .5), end_x = (int)ceil(b - .5);
          BYTE *row = s->pixels + (size_t)y * s->stride;
          for (int x = start_x; x < end_x; x++) {
            memcpy(row + 4 * x, pixel, 4);
          }
          continue;
        }
        if (aliased) { /* pixel centres inside the span */
          a = ceil(a - 0.5);
          b = ceil(b - 0.5);
        }
        int xa = (int)floor(a), xb = (int)ceil(b);
        xa = xa < 0 ? 0 : xa;
        xb = xb > s->width ? s->width : xb;
        for (int x = xa; x < xb; x++) {
          cover[x] += d2d_span(a, b, x) / samples;
        }
        if (xa < xb) {
          touched = 1;
          left = xa < left ? xa : left;
          right = xb > right ? xb : right;
        }
      }
    }
    if (!touched) {
      continue;
    }
    BYTE *row = s->pixels + (size_t)y * s->stride;
    for (int x = left; x < right; x++) {
      double c = cover[x] > 1 ? 1 : cover[x];
      cover[x] = 0;
      if (c > 0) {
        c *= d2d_clip_coverage(clip, x, y, 0);
        double sample[4];
        if (paint->brush) {
          d2d_sample_brush(paint, x, y, sample);
        }
        d2d_blend(row + 4 * x, paint->brush ? sample : paint->solid, c);
      }
    }
  }
  free(cover);
  free(hits);
  free(dirs);
  return 1;
}

/* ---- method tables ------------------------------------------------------ */

#define D2D_UNKNOWN_METHODS(T)                                                         \
  HRESULT (*QueryInterface)(T * This, REFIID riid, void **object);                     \
  ULONG (*AddRef)(T * This);                                                           \
  ULONG (*Release)(T * This);
#define D2D_RESOURCE_METHODS(T)                                                        \
  D2D_UNKNOWN_METHODS(T)                                                               \
  void (*GetFactory)(T * This, ID2D1Factory * *factory);
#define D2D_BRUSH_METHODS(T)                                                           \
  D2D_RESOURCE_METHODS(T)                                                              \
  void (*SetOpacity)(T * This, FLOAT opacity);                                         \
  void (*SetTransform)(T * This, const D2D1_MATRIX_3X2_F *transform);                  \
  FLOAT (*GetOpacity)(T * This);                                                       \
  void (*GetTransform)(T * This, D2D1_MATRIX_3X2_F * transform);
#define D2D_GEOMETRY_METHODS(T)                                                        \
  D2D_RESOURCE_METHODS(T)                                                              \
  HRESULT (*GetBounds)(T * This, const D2D1_MATRIX_3X2_F *transform,                   \
                       D2D1_RECT_F *bounds);                                           \
  HRESULT (*StrokeContainsPoint)(T * This, D2D1_POINT_2F point, FLOAT strokeWidth,     \
                                 ID2D1StrokeStyle * strokeStyle,                       \
                                 const D2D1_MATRIX_3X2_F *transform, FLOAT tolerance,  \
                                 BOOL *contains);                                      \
  HRESULT (*FillContainsPoint)(T * This, D2D1_POINT_2F point,                          \
                               const D2D1_MATRIX_3X2_F *transform, FLOAT tolerance,    \
                               BOOL *contains);                                        \
  HRESULT (*ComputeArea)(T * This, const D2D1_MATRIX_3X2_F *transform,                 \
                         FLOAT tolerance, FLOAT *area);                                \
  HRESULT (*ComputeLength)(T * This, const D2D1_MATRIX_3X2_F *transform,               \
                           FLOAT tolerance, FLOAT *length);                            \
  HRESULT (*GetWidenedBounds)(T *, FLOAT, ID2D1StrokeStyle *,                          \
                              const D2D1_MATRIX_3X2_F *, FLOAT, D2D1_RECT_F *);        \
  HRESULT (*CompareWithGeometry)(T *, ID2D1Geometry *, const D2D1_MATRIX_3X2_F *,      \
                                 FLOAT, D2D1_GEOMETRY_RELATION *);                     \
  HRESULT (*Simplify)(T *, D2D1_GEOMETRY_SIMPLIFICATION_OPTION,                        \
                      const D2D1_MATRIX_3X2_F *, FLOAT,                                \
                      ID2D1SimplifiedGeometrySink *);                                  \
  HRESULT (*Tessellate)(T *, const D2D1_MATRIX_3X2_F *, FLOAT,                         \
                        ID2D1TessellationSink *);                                      \
  HRESULT (*CombineWithGeometry)(T *, ID2D1Geometry *, D2D1_COMBINE_MODE,              \
                                 const D2D1_MATRIX_3X2_F *, FLOAT,                     \
                                 ID2D1SimplifiedGeometrySink *);                       \
  HRESULT (*Outline)(T *, const D2D1_MATRIX_3X2_F *, FLOAT,                            \
                     ID2D1SimplifiedGeometrySink *);                                   \
  HRESULT (*ComputePointAtLength)(T *, FLOAT, const D2D1_MATRIX_3X2_F *, FLOAT,        \
                                  D2D1_POINT_2F *, D2D1_POINT_2F *);                   \
  HRESULT (*Widen)(T *, FLOAT, ID2D1StrokeStyle *, const D2D1_MATRIX_3X2_F *, FLOAT,   \
                   ID2D1SimplifiedGeometrySink *);

typedef struct ID2D1ResourceVtbl {
  D2D_RESOURCE_METHODS(ID2D1Resource)
} ID2D1ResourceVtbl;

struct ID2D1Resource {
  const ID2D1ResourceVtbl *lpVtbl;
};

typedef struct ID2D1BrushVtbl {
  D2D_BRUSH_METHODS(ID2D1Brush)
} ID2D1BrushVtbl;

struct ID2D1Brush {
  const ID2D1BrushVtbl *lpVtbl;
};

typedef struct ID2D1SolidColorBrushVtbl {
  D2D_BRUSH_METHODS(ID2D1SolidColorBrush)
  void (*SetColor)(ID2D1SolidColorBrush *This, const D2D1_COLOR_F *color);
  D2D1_COLOR_F *(*GetColor)(ID2D1SolidColorBrush *This, D2D1_COLOR_F *color);
} ID2D1SolidColorBrushVtbl;

struct ID2D1SolidColorBrush {
  const ID2D1SolidColorBrushVtbl *lpVtbl;
};

#include "path_api.h"

typedef struct ID2D1GeometryVtbl {
  D2D_GEOMETRY_METHODS(ID2D1Geometry)
} ID2D1GeometryVtbl;

struct ID2D1Geometry {
  const ID2D1GeometryVtbl *lpVtbl;
};

typedef struct ID2D1TransformedGeometry ID2D1TransformedGeometry;

typedef struct ID2D1TransformedGeometryVtbl {
  D2D_GEOMETRY_METHODS(ID2D1TransformedGeometry)
  void (*GetSourceGeometry)(ID2D1TransformedGeometry *, ID2D1Geometry **);
  void (*GetTransform)(ID2D1TransformedGeometry *, D2D1_MATRIX_3X2_F *);
} ID2D1TransformedGeometryVtbl;

struct ID2D1TransformedGeometry {
  const ID2D1TransformedGeometryVtbl *lpVtbl;
};

#define ID2D1Factory_CreateTransformedGeometry(t, g, m, o)                             \
  (t)->lpVtbl->CreateTransformedGeometry(t, g, m, o)
#define ID2D1TransformedGeometry_GetSourceGeometry(t, g)                               \
  (t)->lpVtbl->GetSourceGeometry(t, g)
#define ID2D1TransformedGeometry_GetTransform(t, m) (t)->lpVtbl->GetTransform(t, m)
#define ID2D1TransformedGeometry_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1TransformedGeometry_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1TransformedGeometry_QueryInterface(t, i, o)                               \
  (t)->lpVtbl->QueryInterface(t, i, o)
#define ID2D1TransformedGeometry_GetFactory(t, f) (t)->lpVtbl->GetFactory(t, f)
#define ID2D1TransformedGeometry_GetBounds(t, m, b) (t)->lpVtbl->GetBounds(t, m, b)
#define ID2D1TransformedGeometry_FillContainsPoint(t, p, m, f, o)                      \
  (t)->lpVtbl->FillContainsPoint(t, p, m, f, o)
#define ID2D1TransformedGeometry_StrokeContainsPoint(t, p, w, s, m, f, o)              \
  (t)->lpVtbl->StrokeContainsPoint(t, p, w, s, m, f, o)
#define ID2D1TransformedGeometry_ComputeArea(t, m, f, o)                               \
  (t)->lpVtbl->ComputeArea(t, m, f, o)
#define ID2D1TransformedGeometry_ComputeLength(t, m, f, o)                             \
  (t)->lpVtbl->ComputeLength(t, m, f, o)

typedef struct ID2D1RectangleGeometryVtbl {
  D2D_GEOMETRY_METHODS(ID2D1RectangleGeometry)
  void (*GetRect)(ID2D1RectangleGeometry *This, D2D1_RECT_F *rect);
} ID2D1RectangleGeometryVtbl;

struct ID2D1RectangleGeometry {
  const ID2D1RectangleGeometryVtbl *lpVtbl;
};

typedef struct ID2D1RoundedRectangleGeometryVtbl {
  D2D_GEOMETRY_METHODS(ID2D1RoundedRectangleGeometry)
  void (*GetRoundedRect)(ID2D1RoundedRectangleGeometry *This, D2D1_ROUNDED_RECT *rect);
} ID2D1RoundedRectangleGeometryVtbl;

struct ID2D1RoundedRectangleGeometry {
  const ID2D1RoundedRectangleGeometryVtbl *lpVtbl;
};

typedef struct ID2D1EllipseGeometryVtbl {
  D2D_GEOMETRY_METHODS(ID2D1EllipseGeometry)
  void (*GetEllipse)(ID2D1EllipseGeometry *This, D2D1_ELLIPSE *ellipse);
} ID2D1EllipseGeometryVtbl;

struct ID2D1EllipseGeometry {
  const ID2D1EllipseGeometryVtbl *lpVtbl;
};

static const IID IID_ID2D1DrawingStateBlock = {
    0x28506e39, 0xebf6, 0x46a1, {0xbb, 0x47, 0xfd, 0x85, 0x56, 0x5a, 0xb9, 0x57}};

typedef struct {
  D2D1_ANTIALIAS_MODE antialiasMode;
  D2D1_TEXT_ANTIALIAS_MODE textAntialiasMode;
  D2D1_TAG tag1, tag2;
  D2D1_MATRIX_3X2_F transform;
} D2D1_DRAWING_STATE_DESCRIPTION;
typedef struct ID2D1DrawingStateBlock ID2D1DrawingStateBlock;

typedef struct ID2D1DrawingStateBlockVtbl {
  D2D_RESOURCE_METHODS(ID2D1DrawingStateBlock)
  void (*GetDescription)(ID2D1DrawingStateBlock *, D2D1_DRAWING_STATE_DESCRIPTION *);
  void (*SetDescription)(ID2D1DrawingStateBlock *,
                         const D2D1_DRAWING_STATE_DESCRIPTION *);
  void (*SetTextRenderingParams)(ID2D1DrawingStateBlock *, IDWriteRenderingParams *);
  void (*GetTextRenderingParams)(ID2D1DrawingStateBlock *, IDWriteRenderingParams **);
} ID2D1DrawingStateBlockVtbl;

struct ID2D1DrawingStateBlock {
  const ID2D1DrawingStateBlockVtbl *lpVtbl;
};

typedef struct {
  UINT32 x, y;
} D2D1_POINT_2U;

typedef struct {
  UINT32 left, top, right, bottom;
} D2D1_RECT_U;

typedef struct {
  D2D1_PIXEL_FORMAT pixelFormat;
  FLOAT dpiX, dpiY;
} D2D1_BITMAP_PROPERTIES;

typedef enum {
  D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
  D2D1_BITMAP_INTERPOLATION_MODE_LINEAR
} D2D1_BITMAP_INTERPOLATION_MODE;
typedef struct ID2D1Bitmap ID2D1Bitmap;

typedef enum {
  D2D1_EXTEND_MODE_CLAMP,
  D2D1_EXTEND_MODE_WRAP,
  D2D1_EXTEND_MODE_MIRROR
} D2D1_EXTEND_MODE;

typedef enum { D2D1_GAMMA_2_2, D2D1_GAMMA_1_0 } D2D1_GAMMA;

typedef struct {
  FLOAT position;
  D2D1_COLOR_F color;
} D2D1_GRADIENT_STOP;

typedef struct {
  D2D1_POINT_2F startPoint, endPoint;
} D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES;

typedef struct {
  D2D1_POINT_2F center, gradientOriginOffset;
  FLOAT radiusX, radiusY;
} D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES;
typedef struct ID2D1GradientStopCollection ID2D1GradientStopCollection;

typedef struct ID2D1GradientStopCollectionVtbl {
  D2D_RESOURCE_METHODS(ID2D1GradientStopCollection)
  UINT (*GetGradientStopCount)(ID2D1GradientStopCollection *);
  void (*GetGradientStops)(ID2D1GradientStopCollection *, D2D1_GRADIENT_STOP *, UINT);
  D2D1_GAMMA (*GetColorInterpolationGamma)(ID2D1GradientStopCollection *);
  D2D1_EXTEND_MODE (*GetExtendMode)(ID2D1GradientStopCollection *);
} ID2D1GradientStopCollectionVtbl;

struct ID2D1GradientStopCollection {
  const ID2D1GradientStopCollectionVtbl *lpVtbl;
};

#define ID2D1RenderTarget_CreateGradientStopCollection(t, s, n, g, e, o)               \
  (t)->lpVtbl->CreateGradientStopCollection(t, s, n, g, e, o)
#define ID2D1GradientStopCollection_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1GradientStopCollection_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1GradientStopCollection_QueryInterface(t, a, b)                            \
  (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1GradientStopCollection_GetFactory(t, a) (t)->lpVtbl->GetFactory(t, a)
#define ID2D1GradientStopCollection_GetGradientStopCount(t)                            \
  (t)->lpVtbl->GetGradientStopCount(t)
#define ID2D1GradientStopCollection_GetGradientStops(t, a, b)                          \
  (t)->lpVtbl->GetGradientStops(t, a, b)
#define ID2D1GradientStopCollection_GetColorInterpolationGamma(t)                      \
  (t)->lpVtbl->GetColorInterpolationGamma(t)
#define ID2D1GradientStopCollection_GetExtendMode(t) (t)->lpVtbl->GetExtendMode(t)
#define ID2D1RenderTarget_CreateLinearGradientBrush(t, p, b, c, o)                     \
  (t)->lpVtbl->CreateLinearGradientBrush(t, p, b, c, o)
typedef struct ID2D1LinearGradientBrush ID2D1LinearGradientBrush;

typedef struct ID2D1LinearGradientBrushVtbl {
  D2D_BRUSH_METHODS(ID2D1LinearGradientBrush)
  void (*SetStartPoint)(ID2D1LinearGradientBrush *, D2D1_POINT_2F);
  void (*SetEndPoint)(ID2D1LinearGradientBrush *, D2D1_POINT_2F);
  D2D1_POINT_2F *(*GetStartPoint)(ID2D1LinearGradientBrush *, D2D1_POINT_2F *);
  D2D1_POINT_2F *(*GetEndPoint)(ID2D1LinearGradientBrush *, D2D1_POINT_2F *);
  void (*GetGradientStopCollection)(ID2D1LinearGradientBrush *,
                                    ID2D1GradientStopCollection **);
} ID2D1LinearGradientBrushVtbl;

struct ID2D1LinearGradientBrush {
  const ID2D1LinearGradientBrushVtbl *lpVtbl;
};

D2D_API D2D1_POINT_2F
ID2D1LinearGradientBrush_GetStartPoint(ID2D1LinearGradientBrush *b) {
  D2D1_POINT_2F v;
  b->lpVtbl->GetStartPoint(b, &v);
  return v;
}

D2D_API D2D1_POINT_2F
ID2D1LinearGradientBrush_GetEndPoint(ID2D1LinearGradientBrush *b) {
  D2D1_POINT_2F v;
  b->lpVtbl->GetEndPoint(b, &v);
  return v;
}

#define ID2D1LinearGradientBrush_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1LinearGradientBrush_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1LinearGradientBrush_QueryInterface(t, a, b)                               \
  (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1LinearGradientBrush_GetFactory(t, a) (t)->lpVtbl->GetFactory(t, a)
#define ID2D1LinearGradientBrush_SetOpacity(t, a) (t)->lpVtbl->SetOpacity(t, a)
#define ID2D1LinearGradientBrush_GetOpacity(t) (t)->lpVtbl->GetOpacity(t)
#define ID2D1LinearGradientBrush_SetTransform(t, a) (t)->lpVtbl->SetTransform(t, a)
#define ID2D1LinearGradientBrush_GetTransform(t, a) (t)->lpVtbl->GetTransform(t, a)
#define ID2D1LinearGradientBrush_GetGradientStopCollection(t, a)                       \
  (t)->lpVtbl->GetGradientStopCollection(t, a)
#define ID2D1LinearGradientBrush_SetStartPoint(t, a) (t)->lpVtbl->SetStartPoint(t, a)
#define ID2D1LinearGradientBrush_SetEndPoint(t, a) (t)->lpVtbl->SetEndPoint(t, a)
#define ID2D1RenderTarget_CreateRadialGradientBrush(t, p, b, c, o)                     \
  (t)->lpVtbl->CreateRadialGradientBrush(t, p, b, c, o)
typedef struct ID2D1RadialGradientBrush ID2D1RadialGradientBrush;

typedef struct ID2D1RadialGradientBrushVtbl {
  D2D_BRUSH_METHODS(ID2D1RadialGradientBrush)
  void (*SetCenter)(ID2D1RadialGradientBrush *, D2D1_POINT_2F);
  void (*SetGradientOriginOffset)(ID2D1RadialGradientBrush *, D2D1_POINT_2F);
  void (*SetRadiusX)(ID2D1RadialGradientBrush *, FLOAT);
  void (*SetRadiusY)(ID2D1RadialGradientBrush *, FLOAT);
  D2D1_POINT_2F *(*GetCenter)(ID2D1RadialGradientBrush *, D2D1_POINT_2F *);
  D2D1_POINT_2F *(*GetGradientOriginOffset)(ID2D1RadialGradientBrush *,
                                            D2D1_POINT_2F *);
  FLOAT (*GetRadiusX)(ID2D1RadialGradientBrush *);
  FLOAT (*GetRadiusY)(ID2D1RadialGradientBrush *);
  void (*GetGradientStopCollection)(ID2D1RadialGradientBrush *,
                                    ID2D1GradientStopCollection **);
} ID2D1RadialGradientBrushVtbl;

struct ID2D1RadialGradientBrush {
  const ID2D1RadialGradientBrushVtbl *lpVtbl;
};

D2D_API D2D1_POINT_2F ID2D1RadialGradientBrush_GetCenter(ID2D1RadialGradientBrush *b) {
  D2D1_POINT_2F v;
  b->lpVtbl->GetCenter(b, &v);
  return v;
}

D2D_API D2D1_POINT_2F
ID2D1RadialGradientBrush_GetGradientOriginOffset(ID2D1RadialGradientBrush *b) {
  D2D1_POINT_2F v;
  b->lpVtbl->GetGradientOriginOffset(b, &v);
  return v;
}

#define ID2D1RadialGradientBrush_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1RadialGradientBrush_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1RadialGradientBrush_QueryInterface(t, a, b)                               \
  (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1RadialGradientBrush_GetFactory(t, a) (t)->lpVtbl->GetFactory(t, a)
#define ID2D1RadialGradientBrush_SetOpacity(t, a) (t)->lpVtbl->SetOpacity(t, a)
#define ID2D1RadialGradientBrush_GetOpacity(t) (t)->lpVtbl->GetOpacity(t)
#define ID2D1RadialGradientBrush_SetTransform(t, a) (t)->lpVtbl->SetTransform(t, a)
#define ID2D1RadialGradientBrush_GetTransform(t, a) (t)->lpVtbl->GetTransform(t, a)
#define ID2D1RadialGradientBrush_GetGradientStopCollection(t, a)                       \
  (t)->lpVtbl->GetGradientStopCollection(t, a)
#define ID2D1RadialGradientBrush_SetCenter(t, a) (t)->lpVtbl->SetCenter(t, a)
#define ID2D1RadialGradientBrush_SetGradientOriginOffset(t, a)                         \
  (t)->lpVtbl->SetGradientOriginOffset(t, a)
#define ID2D1RadialGradientBrush_SetRadiusX(t, a) (t)->lpVtbl->SetRadiusX(t, a)
#define ID2D1RadialGradientBrush_SetRadiusY(t, a) (t)->lpVtbl->SetRadiusY(t, a)
#define ID2D1RadialGradientBrush_GetRadiusX(t) (t)->lpVtbl->GetRadiusX(t)
#define ID2D1RadialGradientBrush_GetRadiusY(t) (t)->lpVtbl->GetRadiusY(t)

typedef struct {
  D2D1_EXTEND_MODE extendModeX, extendModeY;
  D2D1_BITMAP_INTERPOLATION_MODE interpolationMode;
} D2D1_BITMAP_BRUSH_PROPERTIES;
typedef struct ID2D1BitmapBrush ID2D1BitmapBrush;

typedef struct ID2D1BitmapBrushVtbl {
  D2D_BRUSH_METHODS(ID2D1BitmapBrush)
  void (*SetExtendModeX)(ID2D1BitmapBrush *, D2D1_EXTEND_MODE);
  void (*SetExtendModeY)(ID2D1BitmapBrush *, D2D1_EXTEND_MODE);
  void (*SetInterpolationMode)(ID2D1BitmapBrush *, D2D1_BITMAP_INTERPOLATION_MODE);
  void (*SetBitmap)(ID2D1BitmapBrush *, ID2D1Bitmap *);
  D2D1_EXTEND_MODE (*GetExtendModeX)(ID2D1BitmapBrush *);
  D2D1_EXTEND_MODE (*GetExtendModeY)(ID2D1BitmapBrush *);
  D2D1_BITMAP_INTERPOLATION_MODE (*GetInterpolationMode)(ID2D1BitmapBrush *);
  void (*GetBitmap)(ID2D1BitmapBrush *, ID2D1Bitmap **);
} ID2D1BitmapBrushVtbl;

struct ID2D1BitmapBrush {
  const ID2D1BitmapBrushVtbl *lpVtbl;
};

#define ID2D1RenderTarget_CreateBitmapBrush(t, b, p, s, o)                             \
  (t)->lpVtbl->CreateBitmapBrush(t, b, p, s, o)

#define ID2D1BitmapBrush_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1BitmapBrush_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1BitmapBrush_GetOpacity(t) (t)->lpVtbl->GetOpacity(t)
#define ID2D1BitmapBrush_SetOpacity(t, v) (t)->lpVtbl->SetOpacity(t, v)
#define ID2D1BitmapBrush_SetTransform(t, v) (t)->lpVtbl->SetTransform(t, v)
#define ID2D1BitmapBrush_GetTransform(t, v) (t)->lpVtbl->GetTransform(t, v)
#define ID2D1BitmapBrush_GetFactory(t, v) (t)->lpVtbl->GetFactory(t, v)
#define ID2D1BitmapBrush_SetExtendModeX(t, v) (t)->lpVtbl->SetExtendModeX(t, v)
#define ID2D1BitmapBrush_SetExtendModeY(t, v) (t)->lpVtbl->SetExtendModeY(t, v)
#define ID2D1BitmapBrush_SetInterpolationMode(t, v)                                    \
  (t)->lpVtbl->SetInterpolationMode(t, v)
#define ID2D1BitmapBrush_SetBitmap(t, v) (t)->lpVtbl->SetBitmap(t, v)
#define ID2D1BitmapBrush_GetBitmap(t, v) (t)->lpVtbl->GetBitmap(t, v)
#define ID2D1BitmapBrush_GetExtendModeX(t) (t)->lpVtbl->GetExtendModeX(t)
#define ID2D1BitmapBrush_GetExtendModeY(t) (t)->lpVtbl->GetExtendModeY(t)
#define ID2D1BitmapBrush_GetInterpolationMode(t) (t)->lpVtbl->GetInterpolationMode(t)

typedef struct ID2D1BitmapVtbl {
  D2D_RESOURCE_METHODS(ID2D1Bitmap)
  D2D1_SIZE_F *(*GetSize)(ID2D1Bitmap *, D2D1_SIZE_F *);
  D2D1_SIZE_U *(*GetPixelSize)(ID2D1Bitmap *, D2D1_SIZE_U *);
  D2D1_PIXEL_FORMAT *(*GetPixelFormat)(ID2D1Bitmap *, D2D1_PIXEL_FORMAT *);
  void (*GetDpi)(ID2D1Bitmap *, FLOAT *, FLOAT *);
  HRESULT (*CopyFromBitmap)(ID2D1Bitmap *, const D2D1_POINT_2U *, ID2D1Bitmap *,
                            const D2D1_RECT_U *);
  HRESULT (*CopyFromRenderTarget)(ID2D1Bitmap *, const D2D1_POINT_2U *,
                                  ID2D1RenderTarget *, const D2D1_RECT_U *);
  HRESULT (*CopyFromMemory)(ID2D1Bitmap *, const D2D1_RECT_U *, const void *, UINT32);
} ID2D1BitmapVtbl;

struct ID2D1Bitmap {
  const ID2D1BitmapVtbl *lpVtbl;
};

typedef ID2D1RenderTarget ID2D1BitmapRenderTarget;

typedef enum {
  D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS_NONE = 0,
  D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS_GDI_COMPATIBLE = 1
} D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS;

typedef enum {
  D2D1_LAYER_OPTIONS_NONE = 0,
  D2D1_LAYER_OPTIONS_INITIALIZE_FOR_CLEARTYPE = 1
} D2D1_LAYER_OPTIONS;

typedef struct {
  D2D1_RECT_F contentBounds;
  ID2D1Geometry *geometricMask;
  D2D1_ANTIALIAS_MODE maskAntialiasMode;
  D2D1_MATRIX_3X2_F maskTransform;
  FLOAT opacity;
  ID2D1Brush *opacityBrush;
  D2D1_LAYER_OPTIONS layerOptions;
} D2D1_LAYER_PARAMETERS;

typedef enum {
  D2D1_OPACITY_MASK_CONTENT_GRAPHICS,
  D2D1_OPACITY_MASK_CONTENT_TEXT_NATURAL,
  D2D1_OPACITY_MASK_CONTENT_TEXT_GDI_COMPATIBLE
} D2D1_OPACITY_MASK_CONTENT;
typedef struct ID2D1Layer ID2D1Layer;

typedef struct ID2D1LayerVtbl {
  D2D_RESOURCE_METHODS(ID2D1Layer) D2D1_SIZE_F *(*GetSize)(ID2D1Layer *, D2D1_SIZE_F *);
} ID2D1LayerVtbl;

struct ID2D1Layer {
  const ID2D1LayerVtbl *lpVtbl;
};

D2D_API D2D1_SIZE_F ID2D1Layer_GetSize(ID2D1Layer *l) {
  D2D1_SIZE_F out;
  l->lpVtbl->GetSize(l, &out);
  return out;
}

#define ID2D1Layer_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1Layer_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1Layer_GetFactory(t, f) (t)->lpVtbl->GetFactory(t, f)
#define ID2D1Layer_QueryInterface(t, id, o) (t)->lpVtbl->QueryInterface(t, id, o)
#define ID2D1RenderTarget_CreateSharedBitmap(t, id, b, p, o)                           \
  (t)->lpVtbl->CreateSharedBitmap(t, id, b, p, o)
#define ID2D1RenderTarget_FillOpacityMask(t, b, p, c, d, s)                            \
  (t)->lpVtbl->FillOpacityMask(t, b, p, c, d, s)
#define ID2D1RenderTarget_CreateLayer(t, s, o) (t)->lpVtbl->CreateLayer(t, s, o)
#define ID2D1RenderTarget_PushLayer(t, p, l) (t)->lpVtbl->PushLayer(t, p, l)
#define ID2D1RenderTarget_PopLayer(t) (t)->lpVtbl->PopLayer(t)

typedef struct ID2D1RenderTargetVtbl {
  D2D_RESOURCE_METHODS(ID2D1RenderTarget)
  HRESULT (*CreateBitmap)(ID2D1RenderTarget *, D2D1_SIZE_U, const void *, UINT32,
                          const D2D1_BITMAP_PROPERTIES *, ID2D1Bitmap **);
  HRESULT (*CreateBitmapFromWicBitmap)(ID2D1RenderTarget *, IWICBitmapSource *,
                                       const D2D1_BITMAP_PROPERTIES *, ID2D1Bitmap **);
  void (*DrawBitmap)(ID2D1RenderTarget *, ID2D1Bitmap *, const D2D1_RECT_F *, FLOAT,
                     D2D1_BITMAP_INTERPOLATION_MODE, const D2D1_RECT_F *);
  HRESULT (*CreateGradientStopCollection)(ID2D1RenderTarget *,
                                          const D2D1_GRADIENT_STOP *, UINT, D2D1_GAMMA,
                                          D2D1_EXTEND_MODE,
                                          ID2D1GradientStopCollection **);
  HRESULT (*CreateLinearGradientBrush)(ID2D1RenderTarget *,
                                       const D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES *,
                                       const D2D1_BRUSH_PROPERTIES *,
                                       ID2D1GradientStopCollection *,
                                       ID2D1LinearGradientBrush **);
  HRESULT (*CreateRadialGradientBrush)(ID2D1RenderTarget *,
                                       const D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES *,
                                       const D2D1_BRUSH_PROPERTIES *,
                                       ID2D1GradientStopCollection *,
                                       ID2D1RadialGradientBrush **);
  HRESULT (*CreateSharedBitmap)(ID2D1RenderTarget *, REFIID, void *,
                                const D2D1_BITMAP_PROPERTIES *, ID2D1Bitmap **);
  void (*FillOpacityMask)(ID2D1RenderTarget *, ID2D1Bitmap *, ID2D1Brush *,
                          D2D1_OPACITY_MASK_CONTENT, const D2D1_RECT_F *,
                          const D2D1_RECT_F *);
  HRESULT (*CreateLayer)(ID2D1RenderTarget *, const D2D1_SIZE_F *, ID2D1Layer **);
  void (*PushLayer)(ID2D1RenderTarget *, const D2D1_LAYER_PARAMETERS *, ID2D1Layer *);
  void (*PopLayer)(ID2D1RenderTarget *);
  HRESULT (*CreateBitmapBrush)(ID2D1RenderTarget *, ID2D1Bitmap *,
                               const D2D1_BITMAP_BRUSH_PROPERTIES *,
                               const D2D1_BRUSH_PROPERTIES *, ID2D1BitmapBrush **);
  HRESULT (*CreateSolidColorBrush)(ID2D1RenderTarget *This, const D2D1_COLOR_F *color,
                                   const D2D1_BRUSH_PROPERTIES *properties,
                                   ID2D1SolidColorBrush **brush);
  void (*DrawLine)(ID2D1RenderTarget *This, D2D1_POINT_2F p0, D2D1_POINT_2F p1,
                   ID2D1Brush *brush, FLOAT strokeWidth, ID2D1StrokeStyle *strokeStyle);
  void (*DrawRectangle)(ID2D1RenderTarget *This, const D2D1_RECT_F *rect,
                        ID2D1Brush *brush, FLOAT strokeWidth,
                        ID2D1StrokeStyle *strokeStyle);
  void (*FillRectangle)(ID2D1RenderTarget *This, const D2D1_RECT_F *rect,
                        ID2D1Brush *brush);
  void (*DrawRoundedRectangle)(ID2D1RenderTarget *This, const D2D1_ROUNDED_RECT *rect,
                               ID2D1Brush *brush, FLOAT strokeWidth,
                               ID2D1StrokeStyle *strokeStyle);
  void (*FillRoundedRectangle)(ID2D1RenderTarget *This, const D2D1_ROUNDED_RECT *rect,
                               ID2D1Brush *brush);
  void (*DrawEllipse)(ID2D1RenderTarget *This, const D2D1_ELLIPSE *ellipse,
                      ID2D1Brush *brush, FLOAT strokeWidth,
                      ID2D1StrokeStyle *strokeStyle);
  void (*FillEllipse)(ID2D1RenderTarget *This, const D2D1_ELLIPSE *ellipse,
                      ID2D1Brush *brush);
  void (*DrawGeometry)(ID2D1RenderTarget *This, ID2D1Geometry *geometry,
                       ID2D1Brush *brush, FLOAT strokeWidth,
                       ID2D1StrokeStyle *strokeStyle);
  void (*FillGeometry)(ID2D1RenderTarget *This, ID2D1Geometry *geometry,
                       ID2D1Brush *brush, ID2D1Brush *opacityBrush);
  void (*SetTransform)(ID2D1RenderTarget *This, const D2D1_MATRIX_3X2_F *transform);
  void (*GetTransform)(ID2D1RenderTarget *This, D2D1_MATRIX_3X2_F *transform);
  void (*SetAntialiasMode)(ID2D1RenderTarget *This, D2D1_ANTIALIAS_MODE mode);
  D2D1_ANTIALIAS_MODE (*GetAntialiasMode)(ID2D1RenderTarget *This);
  void (*SetTextAntialiasMode)(ID2D1RenderTarget *This, D2D1_TEXT_ANTIALIAS_MODE mode);
  D2D1_TEXT_ANTIALIAS_MODE (*GetTextAntialiasMode)(ID2D1RenderTarget *This);
  void (*SetTextRenderingParams)(ID2D1RenderTarget *, IDWriteRenderingParams *);
  void (*GetTextRenderingParams)(ID2D1RenderTarget *, IDWriteRenderingParams **);
  void (*SaveDrawingState)(ID2D1RenderTarget *, ID2D1DrawingStateBlock *);
  void (*RestoreDrawingState)(ID2D1RenderTarget *, ID2D1DrawingStateBlock *);
  void (*SetTags)(ID2D1RenderTarget *This, D2D1_TAG tag1, D2D1_TAG tag2);
  void (*GetTags)(ID2D1RenderTarget *This, D2D1_TAG *tag1, D2D1_TAG *tag2);
  void (*PushAxisAlignedClip)(ID2D1RenderTarget *This, const D2D1_RECT_F *rect,
                              D2D1_ANTIALIAS_MODE mode);
  void (*PopAxisAlignedClip)(ID2D1RenderTarget *This);
  void (*Clear)(ID2D1RenderTarget *This, const D2D1_COLOR_F *color);
  void (*BeginDraw)(ID2D1RenderTarget *This);
  HRESULT (*EndDraw)(ID2D1RenderTarget *This, D2D1_TAG *tag1, D2D1_TAG *tag2);
  D2D1_PIXEL_FORMAT *(*GetPixelFormat)(ID2D1RenderTarget *This,
                                       D2D1_PIXEL_FORMAT *format);
  void (*SetDpi)(ID2D1RenderTarget *This, FLOAT dpiX, FLOAT dpiY);
  void (*GetDpi)(ID2D1RenderTarget *This, FLOAT *dpiX, FLOAT *dpiY);
  D2D1_SIZE_F *(*GetSize)(ID2D1RenderTarget *This, D2D1_SIZE_F *size);
  D2D1_SIZE_U *(*GetPixelSize)(ID2D1RenderTarget *This, D2D1_SIZE_U *size);
  HRESULT (*CreateCompatibleRenderTarget)(ID2D1RenderTarget *, const D2D1_SIZE_F *,
                                          const D2D1_SIZE_U *,
                                          const D2D1_PIXEL_FORMAT *,
                                          D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS,
                                          ID2D1BitmapRenderTarget **);
  HRESULT (*Flush)(ID2D1RenderTarget *, D2D1_TAG *, D2D1_TAG *);
  HRESULT (*GetBitmap)(ID2D1BitmapRenderTarget *, ID2D1Bitmap **);
  HRESULT (*CreateMesh)(ID2D1RenderTarget *, ID2D1Mesh **);
  void (*FillMesh)(ID2D1RenderTarget *, ID2D1Mesh *, ID2D1Brush *);
  UINT32 (*GetMaximumBitmapSize)(ID2D1RenderTarget *);
  BOOL (*IsSupported)(ID2D1RenderTarget *, const D2D1_RENDER_TARGET_PROPERTIES *);
  void (*DrawGlyphRun)(ID2D1RenderTarget *, D2D1_POINT_2F, const DWRITE_GLYPH_RUN *,
                       ID2D1Brush *, DWRITE_MEASURING_MODE);
  void (*DrawTextLayout)(ID2D1RenderTarget *, D2D1_POINT_2F, IDWriteTextLayout *,
                         ID2D1Brush *, D2D1_DRAW_TEXT_OPTIONS);
  void (*DrawText)(ID2D1RenderTarget *, const WCHAR *, UINT32, IDWriteTextFormat *,
                   const D2D1_RECT_F *, ID2D1Brush *, D2D1_DRAW_TEXT_OPTIONS,
                   DWRITE_MEASURING_MODE);
  HRESULT (*BindDC)(ID2D1DCRenderTarget *, HDC, const RECT *);
  D2D1_WINDOW_STATE (*CheckWindowState)(ID2D1HwndRenderTarget *);
  HRESULT (*Resize)(ID2D1HwndRenderTarget *, const D2D1_SIZE_U *);
  HWND (*GetHwnd)(ID2D1HwndRenderTarget *);
} ID2D1RenderTargetVtbl;

#define ID2D1HwndRenderTarget_GetHwnd(t) (t)->lpVtbl->GetHwnd(t)
#define ID2D1HwndRenderTarget_Resize(t, s) (t)->lpVtbl->Resize(t, s)
#define ID2D1HwndRenderTarget_CheckWindowState(t) (t)->lpVtbl->CheckWindowState(t)
#define ID2D1HwndRenderTarget_Release(t)                                               \
  ID2D1RenderTarget_Release(((ID2D1RenderTarget *)t))
#define ID2D1HwndRenderTarget_AddRef(t) (t)->lpVtbl->AddRef((ID2D1RenderTarget *)t)
#define ID2D1HwndRenderTarget_QueryInterface(t, id, o)                                 \
  ID2D1RenderTarget_QueryInterface(((ID2D1RenderTarget *)t), id, o)
#define ID2D1HwndRenderTarget_BeginDraw(t)                                             \
  ID2D1RenderTarget_BeginDraw(((ID2D1RenderTarget *)t))
#define ID2D1HwndRenderTarget_EndDraw(t, a, b)                                         \
  ID2D1RenderTarget_EndDraw(((ID2D1RenderTarget *)t), a, b)
#define ID2D1HwndRenderTarget_Clear(t, c)                                              \
  ID2D1RenderTarget_Clear(((ID2D1RenderTarget *)t), c)
#define ID2D1HwndRenderTarget_GetPixelSize(t)                                          \
  ID2D1RenderTarget_GetPixelSize((ID2D1RenderTarget *)t)
#define ID2D1HwndRenderTarget_GetSize(t)                                               \
  ID2D1RenderTarget_GetSize((ID2D1RenderTarget *)t)

#define ID2D1RenderTarget_QueryInterface(t, id, out)                                   \
  (t)->lpVtbl->QueryInterface(t, id, out)
#define ID2D1DCRenderTarget_BindDC(t, dc, r) (t)->lpVtbl->BindDC(t, dc, r)
#define ID2D1DCRenderTarget_BeginDraw(t)                                               \
  ID2D1RenderTarget_BeginDraw(((ID2D1RenderTarget *)t))
#define ID2D1DCRenderTarget_EndDraw(t, a, b)                                           \
  ID2D1RenderTarget_EndDraw(((ID2D1RenderTarget *)t), a, b)
#define ID2D1DCRenderTarget_Clear(t, c)                                                \
  ID2D1RenderTarget_Clear(((ID2D1RenderTarget *)t), c)
#define ID2D1DCRenderTarget_Release(t)                                                 \
  ID2D1RenderTarget_Release(((ID2D1RenderTarget *)t))
#define ID2D1DCRenderTarget_AddRef(t) (t)->lpVtbl->AddRef((ID2D1RenderTarget *)t)
#define ID2D1DCRenderTarget_QueryInterface(t, id, out)                                 \
  ID2D1RenderTarget_QueryInterface(((ID2D1RenderTarget *)t), id, out)

#define ID2D1RenderTarget_DrawGlyphRun(self, a, b, c, d)                               \
  (self)->lpVtbl->DrawGlyphRun(self, a, b, c, d)
#define ID2D1RenderTarget_DrawTextLayout(self, a, b, c, d)                             \
  (self)->lpVtbl->DrawTextLayout(self, a, b, c, d)
#define ID2D1RenderTarget_DrawText(self, a, b, c, d, e, f, g)                          \
  (self)->lpVtbl->DrawText(self, a, b, c, d, e, f, g)

#define ID2D1RenderTarget_GetMaximumBitmapSize(t) (t)->lpVtbl->GetMaximumBitmapSize(t)
#define ID2D1RenderTarget_IsSupported(t, p) (t)->lpVtbl->IsSupported(t, p)

#define ID2D1Bitmap_CopyFromRenderTarget(t, p, r, s)                                   \
  (t)->lpVtbl->CopyFromRenderTarget(t, p, r, s)
#define ID2D1RenderTarget_CreateCompatibleRenderTarget(t, a, b, c, d, e)               \
  (t)->lpVtbl->CreateCompatibleRenderTarget(t, a, b, c, d, e)
#define ID2D1RenderTarget_Flush(t, a, b) (t)->lpVtbl->Flush(t, a, b)
#define ID2D1BitmapRenderTarget_GetBitmap(t, b) (t)->lpVtbl->GetBitmap(t, b)
#define ID2D1BitmapRenderTarget_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1BitmapRenderTarget_BeginDraw(t) (t)->lpVtbl->BeginDraw(t)
#define ID2D1BitmapRenderTarget_EndDraw(t, a, b) (t)->lpVtbl->EndDraw(t, a, b)
#define ID2D1BitmapRenderTarget_Clear(t, a) (t)->lpVtbl->Clear(t, a)
#define ID2D1BitmapRenderTarget_DrawBitmap(t, a, b, c, d, e)                           \
  (t)->lpVtbl->DrawBitmap(t, a, b, c, d, e)
#define ID2D1BitmapRenderTarget_FillRectangle(t, a, b)                                 \
  (t)->lpVtbl->FillRectangle(t, a, b)

struct ID2D1RenderTarget {
  const ID2D1RenderTargetVtbl *lpVtbl;
};

typedef struct ID2D1FactoryVtbl {
  D2D_UNKNOWN_METHODS(ID2D1Factory)
  HRESULT (*ReloadSystemMetrics)(ID2D1Factory *This);
  void (*GetDesktopDpi)(ID2D1Factory *This, FLOAT *dpiX, FLOAT *dpiY);
  HRESULT (*CreateRectangleGeometry)(ID2D1Factory *This, const D2D1_RECT_F *rect,
                                     ID2D1RectangleGeometry **geometry);
  HRESULT (*CreateRoundedRectangleGeometry)(ID2D1Factory *This,
                                            const D2D1_ROUNDED_RECT *rect,
                                            ID2D1RoundedRectangleGeometry **geometry);
  HRESULT (*CreateEllipseGeometry)(ID2D1Factory *This, const D2D1_ELLIPSE *ellipse,
                                   ID2D1EllipseGeometry **geometry);
  HRESULT (*CreateTransformedGeometry)(ID2D1Factory *, ID2D1Geometry *,
                                       const D2D1_MATRIX_3X2_F *,
                                       ID2D1TransformedGeometry **);
  HRESULT (*CreateDrawingStateBlock)(ID2D1Factory *,
                                     const D2D1_DRAWING_STATE_DESCRIPTION *,
                                     IDWriteRenderingParams *,
                                     ID2D1DrawingStateBlock **);
  HRESULT (*CreateWicBitmapRenderTarget)(
      ID2D1Factory *This, IWICBitmap *target,
      const D2D1_RENDER_TARGET_PROPERTIES *properties,
      ID2D1RenderTarget **renderTarget);
  HRESULT (*CreatePathGeometry)(ID2D1Factory *, ID2D1PathGeometry **);
  HRESULT (*CreateGeometryGroup)(ID2D1Factory *, D2D1_FILL_MODE, ID2D1Geometry **,
                                 UINT32, ID2D1GeometryGroup **);
  HRESULT (*CreateStrokeStyle)(ID2D1Factory *, const D2D1_STROKE_STYLE_PROPERTIES *,
                               const FLOAT *, UINT32, ID2D1StrokeStyle **);
  HRESULT (*CreateDCRenderTarget)(ID2D1Factory *, const D2D1_RENDER_TARGET_PROPERTIES *,
                                  ID2D1DCRenderTarget **);
  HRESULT (*CreateHwndRenderTarget)(ID2D1Factory *,
                                    const D2D1_RENDER_TARGET_PROPERTIES *,
                                    const D2D1_HWND_RENDER_TARGET_PROPERTIES *,
                                    ID2D1HwndRenderTarget **);
  HRESULT (*CreateDxgiSurfaceRenderTarget)(ID2D1Factory *, IDXGISurface *,
                                           const D2D1_RENDER_TARGET_PROPERTIES *,
                                           ID2D1RenderTarget **);
} ID2D1FactoryVtbl;

#define ID2D1Factory_CreateHwndRenderTarget(f, p, w, o)                                \
  (f)->lpVtbl->CreateHwndRenderTarget(f, p, w, o)
#define ID2D1Factory_CreateDxgiSurfaceRenderTarget(f, s, p, o)                         \
  (f)->lpVtbl->CreateDxgiSurfaceRenderTarget(f, s, p, o)

#define ID2D1Factory_CreateDCRenderTarget(f, p, out)                                   \
  (f)->lpVtbl->CreateDCRenderTarget(f, p, out)

struct ID2D1Factory {
  const ID2D1FactoryVtbl *lpVtbl;
};

/* Aggregates return through a pointer in the method table, matching the
 * Windows ABI; these wrappers return them by value as documented. */
D2D_API D2D1_COLOR_F ID2D1SolidColorBrush_GetColor(ID2D1SolidColorBrush *b) {
  D2D1_COLOR_F c;
  b->lpVtbl->GetColor(b, &c);
  return c;
}

D2D_API D2D1_PIXEL_FORMAT ID2D1RenderTarget_GetPixelFormat(ID2D1RenderTarget *t) {
  D2D1_PIXEL_FORMAT f;
  t->lpVtbl->GetPixelFormat(t, &f);
  return f;
}

D2D_API D2D1_SIZE_F ID2D1RenderTarget_GetSize(ID2D1RenderTarget *t) {
  D2D1_SIZE_F s;
  t->lpVtbl->GetSize(t, &s);
  return s;
}

D2D_API D2D1_SIZE_U ID2D1RenderTarget_GetPixelSize(ID2D1RenderTarget *t) {
  D2D1_SIZE_U s;
  t->lpVtbl->GetPixelSize(t, &s);
  return s;
}

#define ID2D1Factory_QueryInterface(this, A, B)                                        \
  (this)->lpVtbl->QueryInterface(this, A, B)
#define ID2D1Factory_AddRef(this) (this)->lpVtbl->AddRef(this)
#define ID2D1Factory_CreateDrawingStateBlock(t, a, b, c)                               \
  (t)->lpVtbl->CreateDrawingStateBlock(t, a, b, c)
#define ID2D1RenderTarget_SetTextRenderingParams(t, a)                                 \
  (t)->lpVtbl->SetTextRenderingParams(t, a)
#define ID2D1RenderTarget_GetTextRenderingParams(t, a)                                 \
  (t)->lpVtbl->GetTextRenderingParams(t, a)
#define ID2D1RenderTarget_SaveDrawingState(t, a) (t)->lpVtbl->SaveDrawingState(t, a)
#define ID2D1RenderTarget_RestoreDrawingState(t, a)                                    \
  (t)->lpVtbl->RestoreDrawingState(t, a)
#define ID2D1DrawingStateBlock_QueryInterface(t, a, b)                                 \
  (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1DrawingStateBlock_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1DrawingStateBlock_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1DrawingStateBlock_GetFactory(t, a) (t)->lpVtbl->GetFactory(t, a)
#define ID2D1DrawingStateBlock_GetDescription(t, a) (t)->lpVtbl->GetDescription(t, a)
#define ID2D1DrawingStateBlock_SetDescription(t, a) (t)->lpVtbl->SetDescription(t, a)
#define ID2D1DrawingStateBlock_SetTextRenderingParams(t, a)                            \
  (t)->lpVtbl->SetTextRenderingParams(t, a)
#define ID2D1DrawingStateBlock_GetTextRenderingParams(t, a)                            \
  (t)->lpVtbl->GetTextRenderingParams(t, a)
#define ID2D1Bitmap_QueryInterface(t, a, b) (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1Bitmap_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1Bitmap_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1Bitmap_GetFactory(t, a) (t)->lpVtbl->GetFactory(t, a)
#define ID2D1Bitmap_GetDpi(t, a, b) (t)->lpVtbl->GetDpi(t, a, b)
#define ID2D1Bitmap_CopyFromBitmap(t, a, b, c) (t)->lpVtbl->CopyFromBitmap(t, a, b, c)
#define ID2D1Bitmap_CopyFromMemory(t, a, b, c) (t)->lpVtbl->CopyFromMemory(t, a, b, c)
#define ID2D1RenderTarget_CreateBitmap(t, a, b, c, d, e)                               \
  (t)->lpVtbl->CreateBitmap(t, a, b, c, d, e)
#define ID2D1RenderTarget_CreateBitmapFromWicBitmap(t, a, b, c)                        \
  (t)->lpVtbl->CreateBitmapFromWicBitmap(t, a, b, c)
#define ID2D1RenderTarget_DrawBitmap(t, a, b, c, d, e)                                 \
  (t)->lpVtbl->DrawBitmap(t, a, b, c, d, e)

D2D_API D2D1_SIZE_F ID2D1Bitmap_GetSize(ID2D1Bitmap *b) {
  D2D1_SIZE_F value;
  b->lpVtbl->GetSize(b, &value);
  return value;
}

D2D_API D2D1_SIZE_U ID2D1Bitmap_GetPixelSize(ID2D1Bitmap *b) {
  D2D1_SIZE_U value;
  b->lpVtbl->GetPixelSize(b, &value);
  return value;
}

D2D_API D2D1_PIXEL_FORMAT ID2D1Bitmap_GetPixelFormat(ID2D1Bitmap *b) {
  D2D1_PIXEL_FORMAT value;
  b->lpVtbl->GetPixelFormat(b, &value);
  return value;
}

#define ID2D1Factory_Release(this) (this)->lpVtbl->Release(this)
#define ID2D1Factory_GetDesktopDpi(this, A, B) (this)->lpVtbl->GetDesktopDpi(this, A, B)
#define ID2D1Factory_CreateRectangleGeometry(this, A, B)                               \
  (this)->lpVtbl->CreateRectangleGeometry(this, A, B)
#define ID2D1Factory_CreateRoundedRectangleGeometry(this, A, B)                        \
  (this)->lpVtbl->CreateRoundedRectangleGeometry(this, A, B)
#define ID2D1Factory_CreateEllipseGeometry(this, A, B)                                 \
  (this)->lpVtbl->CreateEllipseGeometry(this, A, B)
#define ID2D1Factory_CreateWicBitmapRenderTarget(this, A, B, C)                        \
  (this)->lpVtbl->CreateWicBitmapRenderTarget(this, A, B, C)
#define ID2D1Resource_GetFactory(this, A) (this)->lpVtbl->GetFactory(this, A)
#define ID2D1Resource_Release(this) (this)->lpVtbl->Release(this)
#define ID2D1Brush_Release(this) (this)->lpVtbl->Release(this)
#define ID2D1Brush_SetOpacity(this, A) (this)->lpVtbl->SetOpacity(this, A)
#define ID2D1Brush_GetOpacity(this) (this)->lpVtbl->GetOpacity(this)
#define ID2D1Brush_SetTransform(this, A) (this)->lpVtbl->SetTransform(this, A)
#define ID2D1Brush_GetTransform(this, A) (this)->lpVtbl->GetTransform(this, A)
#define ID2D1SolidColorBrush_Release(this) (this)->lpVtbl->Release(this)
#define ID2D1SolidColorBrush_SetOpacity(this, A) (this)->lpVtbl->SetOpacity(this, A)
#define ID2D1SolidColorBrush_SetColor(this, A) (this)->lpVtbl->SetColor(this, A)
#define ID2D1Geometry_Release(this) (this)->lpVtbl->Release(this)
#define ID2D1Geometry_GetBounds(this, A, B) (this)->lpVtbl->GetBounds(this, A, B)
#define ID2D1Geometry_StrokeContainsPoint(this, A, B, C, D, E, F)                      \
  (this)->lpVtbl->StrokeContainsPoint(this, A, B, C, D, E, F)
#define ID2D1Geometry_FillContainsPoint(this, A, B, C, D)                              \
  (this)->lpVtbl->FillContainsPoint(this, A, B, C, D)
#define ID2D1Geometry_ComputeArea(this, A, B, C)                                       \
  (this)->lpVtbl->ComputeArea(this, A, B, C)
#define ID2D1Geometry_ComputeLength(this, A, B, C)                                     \
  (this)->lpVtbl->ComputeLength(this, A, B, C)
#define ID2D1RectangleGeometry_Release(this) (this)->lpVtbl->Release(this)
#define ID2D1RectangleGeometry_GetRect(this, A) (this)->lpVtbl->GetRect(this, A)
#define ID2D1RoundedRectangleGeometry_Release(this) (this)->lpVtbl->Release(this)
#define ID2D1RoundedRectangleGeometry_GetRoundedRect(this, A)                          \
  (this)->lpVtbl->GetRoundedRect(this, A)
#define ID2D1EllipseGeometry_Release(this) (this)->lpVtbl->Release(this)
#define ID2D1EllipseGeometry_GetEllipse(this, A) (this)->lpVtbl->GetEllipse(this, A)
#define ID2D1RenderTarget_Release(this) (this)->lpVtbl->Release(this)
#define ID2D1RenderTarget_GetFactory(this, A) (this)->lpVtbl->GetFactory(this, A)
#define ID2D1RenderTarget_CreateSolidColorBrush(this, A, B, C)                         \
  (this)->lpVtbl->CreateSolidColorBrush(this, A, B, C)
#define ID2D1RenderTarget_DrawLine(this, A, B, C, D, E)                                \
  (this)->lpVtbl->DrawLine(this, A, B, C, D, E)
#define ID2D1RenderTarget_DrawRectangle(this, A, B, C, D)                              \
  (this)->lpVtbl->DrawRectangle(this, A, B, C, D)
#define ID2D1RenderTarget_FillRectangle(this, A, B)                                    \
  (this)->lpVtbl->FillRectangle(this, A, B)
#define ID2D1RenderTarget_DrawRoundedRectangle(this, A, B, C, D)                       \
  (this)->lpVtbl->DrawRoundedRectangle(this, A, B, C, D)
#define ID2D1RenderTarget_FillRoundedRectangle(this, A, B)                             \
  (this)->lpVtbl->FillRoundedRectangle(this, A, B)
#define ID2D1RenderTarget_DrawEllipse(this, A, B, C, D)                                \
  (this)->lpVtbl->DrawEllipse(this, A, B, C, D)
#define ID2D1RenderTarget_FillEllipse(this, A, B)                                      \
  (this)->lpVtbl->FillEllipse(this, A, B)
#define ID2D1RenderTarget_DrawGeometry(this, A, B, C, D)                               \
  (this)->lpVtbl->DrawGeometry(this, A, B, C, D)
#define ID2D1RenderTarget_FillGeometry(this, A, B, C)                                  \
  (this)->lpVtbl->FillGeometry(this, A, B, C)
#define ID2D1RenderTarget_SetTransform(this, A) (this)->lpVtbl->SetTransform(this, A)
#define ID2D1RenderTarget_GetTransform(this, A) (this)->lpVtbl->GetTransform(this, A)
#define ID2D1RenderTarget_SetAntialiasMode(this, A)                                    \
  (this)->lpVtbl->SetAntialiasMode(this, A)
#define ID2D1RenderTarget_GetAntialiasMode(this) (this)->lpVtbl->GetAntialiasMode(this)
#define ID2D1RenderTarget_SetTextAntialiasMode(this, A)                                \
  (this)->lpVtbl->SetTextAntialiasMode(this, A)
#define ID2D1RenderTarget_GetTextAntialiasMode(this)                                   \
  (this)->lpVtbl->GetTextAntialiasMode(this)
#define ID2D1RenderTarget_SetTags(this, A, B) (this)->lpVtbl->SetTags(this, A, B)
#define ID2D1RenderTarget_GetTags(this, A, B) (this)->lpVtbl->GetTags(this, A, B)
#define ID2D1RenderTarget_PushAxisAlignedClip(this, A, B)                              \
  (this)->lpVtbl->PushAxisAlignedClip(this, A, B)
#define ID2D1RenderTarget_PopAxisAlignedClip(this)                                     \
  (this)->lpVtbl->PopAxisAlignedClip(this)
#define ID2D1RenderTarget_Clear(this, A) (this)->lpVtbl->Clear(this, A)
#define ID2D1RenderTarget_BeginDraw(this) (this)->lpVtbl->BeginDraw(this)
#define ID2D1RenderTarget_EndDraw(this, A, B) (this)->lpVtbl->EndDraw(this, A, B)
#define ID2D1RenderTarget_SetDpi(this, A, B) (this)->lpVtbl->SetDpi(this, A, B)
#define ID2D1RenderTarget_GetDpi(this, A, B) (this)->lpVtbl->GetDpi(this, A, B)

/* ---- objects ------------------------------------------------------------ */

typedef struct {
  D2dObject base;
} D2dFactory;

typedef struct {
  D2dObject base;
  ID2D1Factory *factory;
} D2dResource;

typedef struct {
  D2dResource resource;
  FLOAT opacity;
  D2D1_MATRIX_3X2_F transform;
  D2D1_COLOR_F color;
  int kind;
} D2dBrush;

enum { D2D_BRUSH_SOLID, D2D_BRUSH_TILE, D2D_BRUSH_LINEAR, D2D_BRUSH_RADIAL };

typedef struct {
  D2dResource resource;
  D2dShape shape;
  D2D1_ROUNDED_RECT source; /* the creation arguments, returned unchanged */
  D2D1_ELLIPSE ellipse;
  const D2D1_MATRIX_3X2_F *local;
  struct D2dPath *path;
} D2dGeometry;

D2D_API D2D1_MATRIX_3X2_F d2d_geometry_matrix(const D2dGeometry *g,
                                              const D2D1_MATRIX_3X2_F *m) {
  if (!m) {
    return g->local ? *g->local : d2d_identity;
  }
  return g->local ? d2d_multiply(g->local, m) : *m;
}

typedef struct {
  ID2D1GdiInteropRenderTarget iface;
  ID2D1RenderTarget *owner;
} D2dInterop;
typedef struct D2dLayerFrame D2dLayerFrame;

enum { D2D_CLIP_DEPTH = 32 };

typedef struct {
  D2dResource resource;
  IWICBitmap *bitmap;
  ID2D1Bitmap *backing;
  D2dSurface surface;
  D2D1_DRAWING_STATE_DESCRIPTION state;
  IDWriteRenderingParams *params;
  FLOAT dpi_x, dpi_y;
  int drawing, clips;
  HRESULT error;
  D2D1_TAG error_tag1, error_tag2;
  D2dLayerFrame *layers;
  D2dClip clip[D2D_CLIP_DEPTH + 1];
  int clip_aliased[D2D_CLIP_DEPTH + 1];
  BOOL dc_target, gdi_compatible, acquired;
  D2D1_ALPHA_MODE alpha;
  HDC bound;
  RECT region;
  DwMemoryDC staging;
  D2dInterop interop;
  D2dWindow *window;
  D2D1_PRESENT_OPTIONS present_options;
  IDXGISurface *shared;
} D2dTarget;

/* SetTags and RestoreDrawingState can change both labels before the caller
 * asks for the first failed operation. Keep its labels with its HRESULT. */
D2D_API void d2d_target_error(D2dTarget *t, HRESULT hr) {
  if (SUCCEEDED(t->error) && FAILED(hr)) {
    t->error = hr;
    t->error_tag1 = t->state.tag1;
    t->error_tag2 = t->state.tag2;
  }
}

D2D_API void d2d_resource_destroy(void *self) {
  D2dResource *r = (D2dResource *)self;
  if (r->factory) {
    d2d_release(r->factory);
  }
}

D2D_API void d2d_resource_init(D2dResource *r, ID2D1Factory *factory) {
  r->factory = factory;
  r->base.destroy = d2d_resource_destroy;
  d2d_add_ref(factory);
}

D2D_API void d2d_get_factory(void *self, ID2D1Factory **factory) {
  ID2D1Factory *f = ((D2dResource *)self)->factory;
  d2d_add_ref(f);
  *factory = f;
}

/* Brushes. */
D2D_API HRESULT d2d_brush_query(ID2D1SolidColorBrush *b, REFIID riid, void **o) {
  return d2d_query(b, riid, o);
}

D2D_API ULONG d2d_brush_add_ref(ID2D1SolidColorBrush *b) {
  return d2d_add_ref(b);
}

D2D_API ULONG d2d_brush_release(ID2D1SolidColorBrush *b) {
  return d2d_release(b);
}

D2D_API void d2d_brush_factory(ID2D1SolidColorBrush *b, ID2D1Factory **f) {
  d2d_get_factory(b, f);
}

D2D_API void d2d_brush_set_opacity(ID2D1SolidColorBrush *b, FLOAT opacity) {
  ((D2dBrush *)b)->opacity = opacity;
}

D2D_API void d2d_brush_set_transform(ID2D1SolidColorBrush *b,
                                     const D2D1_MATRIX_3X2_F *m) {
  ((D2dBrush *)b)->transform = *m;
}

D2D_API FLOAT d2d_brush_get_opacity(ID2D1SolidColorBrush *b) {
  return ((D2dBrush *)b)->opacity;
}

D2D_API void d2d_brush_get_transform(ID2D1SolidColorBrush *b, D2D1_MATRIX_3X2_F *m) {
  *m = ((D2dBrush *)b)->transform;
}

D2D_API void d2d_brush_set_color(ID2D1SolidColorBrush *b, const D2D1_COLOR_F *c) {
  ((D2dBrush *)b)->color = *c;
}

D2D_API D2D1_COLOR_F *d2d_brush_get_color(ID2D1SolidColorBrush *b, D2D1_COLOR_F *c) {
  *c = ((D2dBrush *)b)->color;
  return c;
}

static const ID2D1SolidColorBrushVtbl d2d_brush_methods = {
    d2d_brush_query,       d2d_brush_add_ref,       d2d_brush_release,
    d2d_brush_factory,     d2d_brush_set_opacity,   d2d_brush_set_transform,
    d2d_brush_get_opacity, d2d_brush_get_transform, d2d_brush_set_color,
    d2d_brush_get_color};
static const IID *const d2d_brush_iids[] = {&IID_ID2D1Resource, &IID_ID2D1Brush,
                                            &IID_ID2D1SolidColorBrush, NULL};

/* Geometries share one implementation; the method tables differ only in the
 * type of THIS and the final accessor. */
#include "path_math.h"

D2D_API HRESULT d2d_geometry_bounds(ID2D1Geometry *g, const D2D1_MATRIX_3X2_F *m,
                                    D2D1_RECT_F *bounds) {
  if (((D2dGeometry *)g)->path) {
    return d2d_path_bounds(g, m, 0, bounds);
  }
  D2dPolygon p = {0};
  if (!bounds) {
    return E_INVALIDARG;
  }
  D2D1_MATRIX_3X2_F matrix = d2d_geometry_matrix((D2dGeometry *)g, m);
  if (!d2d_outline(&p, &((D2dGeometry *)g)->shape, &matrix, 0, 0, 1)) {
    d2d_polygon_free(&p);
    return E_OUTOFMEMORY;
  }
  double l = 1e300, t = 1e300, r = -1e300, b = -1e300;
  for (int i = 0; i < p.count; i++) {
    double x = p.xy[2 * i], y = p.xy[2 * i + 1];
    l = x < l ? x : l;
    t = y < t ? y : t;
    r = x > r ? x : r;
    b = y > b ? y : b;
  }
  d2d_polygon_free(&p);
  bounds->left = (FLOAT)l;
  bounds->top = (FLOAT)t;
  bounds->right = (FLOAT)r;
  bounds->bottom = (FLOAT)b;
  return S_OK;
}

D2D_API HRESULT d2d_geometry_fill_contains(ID2D1Geometry *g, D2D1_POINT_2F point,
                                           const D2D1_MATRIX_3X2_F *m, FLOAT tolerance,
                                           BOOL *contains) {
  if (((D2dGeometry *)g)->path) {
    return d2d_path_hit(g, m, point, 0, tolerance, contains);
  }
  D2dPolygon p = {0};
  if (!contains) {
    return E_INVALIDARG;
  }
  D2D1_MATRIX_3X2_F matrix = d2d_geometry_matrix((D2dGeometry *)g, m);
  if (!d2d_outline(&p, &((D2dGeometry *)g)->shape, &matrix, 0, 0, 1)) {
    d2d_polygon_free(&p);
    return E_OUTOFMEMORY;
  }
  double tol = tolerance > 0 ? tolerance : D2D1_DEFAULT_FLATTENING_TOLERANCE;
  *contains = d2d_winding(&p, point.x, point.y) != 0 ||
              d2d_edge_distance(&p, point.x, point.y) <= tol * tol;
  d2d_polygon_free(&p);
  return S_OK;
}

D2D_API HRESULT d2d_geometry_stroke_contains(ID2D1Geometry *g, D2D1_POINT_2F point,
                                             FLOAT width, ID2D1StrokeStyle *style,
                                             const D2D1_MATRIX_3X2_F *m,
                                             FLOAT tolerance, BOOL *contains) {
  if (((D2dGeometry *)g)->path) {
    return d2d_path_hit(g, m, point, width, tolerance, contains);
  }
  (void)style;
  D2dPolygon p = {0};
  if (!contains) {
    return E_INVALIDARG;
  }
  D2D1_MATRIX_3X2_F matrix = d2d_geometry_matrix((D2dGeometry *)g, m);
  if (!d2d_outline(&p, &((D2dGeometry *)g)->shape, &matrix, 0, 0, 1)) {
    d2d_polygon_free(&p);
    return E_OUTOFMEMORY;
  }
  double reach =
      width / 2 + (tolerance > 0 ? tolerance : D2D1_DEFAULT_FLATTENING_TOLERANCE);
  *contains = d2d_edge_distance(&p, point.x, point.y) <= reach * reach;
  d2d_polygon_free(&p);
  return S_OK;
}

D2D_API HRESULT d2d_geometry_area(ID2D1Geometry *g, const D2D1_MATRIX_3X2_F *m,
                                  FLOAT tolerance, FLOAT *area) {
  if (((D2dGeometry *)g)->path) {
    return d2d_path_area(g, m, tolerance, area);
  }
  (void)tolerance;
  const D2dShape *s = &((D2dGeometry *)g)->shape;
  D2D1_MATRIX_3X2_F matrix = d2d_geometry_matrix((D2dGeometry *)g, m);
  const D2D1_MATRIX_3X2_F *t = &matrix;
  if (!area) {
    return E_INVALIDARG;
  }
  double w = s->x1 - s->x0, h = s->y1 - s->y0, value = w * h;
  if (s->kind == D2D_SHAPE_ELLIPSE) {
    value = 3.14159265358979323846 * w * h / 4;
  } else if (s->kind == D2D_SHAPE_ROUNDED && s->rx > 0 && s->ry > 0) {
    double rx = s->rx > w / 2 ? w / 2 : s->rx, ry = s->ry > h / 2 ? h / 2 : s->ry;
    value -= (4 - 3.14159265358979323846) * rx * ry;
  }
  *area = (FLOAT)fabs(value * ((double)t->_11 * t->_22 - (double)t->_12 * t->_21));
  return S_OK;
}

D2D_API HRESULT d2d_geometry_length(ID2D1Geometry *g, const D2D1_MATRIX_3X2_F *m,
                                    FLOAT tolerance, FLOAT *length) {
  if (((D2dGeometry *)g)->path) {
    return d2d_measure(g, m, tolerance, 0, NULL, NULL, length);
  }
  (void)tolerance;
  D2dPolygon p = {0};
  if (!length) {
    return E_INVALIDARG;
  }
  D2D1_MATRIX_3X2_F matrix = d2d_geometry_matrix((D2dGeometry *)g, m);
  if (!d2d_outline(&p, &((D2dGeometry *)g)->shape, &matrix, 0, 0, 1)) {
    d2d_polygon_free(&p);
    return E_OUTOFMEMORY;
  }
  double total = 0;
  for (int i = 0; i < p.count; i++) {
    int j = (i + 1) % p.count;
    double dx = p.xy[2 * j] - p.xy[2 * i], dy = p.xy[2 * j + 1] - p.xy[2 * i + 1];
    total += sqrt(dx * dx + dy * dy);
  }
  d2d_polygon_free(&p);
  *length = (FLOAT)total;
  return S_OK;
}

D2D_API HRESULT d2d_geometry_query(ID2D1Geometry *g, REFIID riid, void **o) {
  return d2d_query(g, riid, o);
}

D2D_API ULONG d2d_geometry_add_ref(ID2D1Geometry *g) {
  return d2d_add_ref(g);
}

D2D_API ULONG d2d_geometry_release(ID2D1Geometry *g) {
  return d2d_release(g);
}

D2D_API void d2d_geometry_factory(ID2D1Geometry *g, ID2D1Factory **f) {
  d2d_get_factory(g, f);
}

D2D_API void d2d_geometry_rect(ID2D1Geometry *g, D2D1_RECT_F *rect) {
  *rect = ((D2dGeometry *)g)->source.rect;
}

D2D_API void d2d_geometry_rounded(ID2D1Geometry *g, D2D1_ROUNDED_RECT *rect) {
  *rect = ((D2dGeometry *)g)->source;
}

D2D_API void d2d_geometry_ellipse(ID2D1Geometry *g, D2D1_ELLIPSE *ellipse) {
  *ellipse = ((D2dGeometry *)g)->ellipse;
}

/* The method tables store the shared functions through their documented
 * signatures; only the type of THIS differs. */
#define D2D_GEOMETRY_TABLE(T)                                                          \
  (HRESULT(*)(T *, REFIID, void **)) d2d_geometry_query,                               \
      (ULONG(*)(T *))d2d_geometry_add_ref, (ULONG(*)(T *))d2d_geometry_release,        \
      (void (*)(T *, ID2D1Factory **))d2d_geometry_factory,                            \
      (HRESULT(*)(T *, const D2D1_MATRIX_3X2_F *, D2D1_RECT_F *))d2d_geometry_bounds,  \
      (HRESULT(*)(T *, D2D1_POINT_2F, FLOAT, ID2D1StrokeStyle *,                       \
                  const D2D1_MATRIX_3X2_F *, FLOAT,                                    \
                  BOOL *))d2d_geometry_stroke_contains,                                \
      (HRESULT(*)(T *, D2D1_POINT_2F, const D2D1_MATRIX_3X2_F *, FLOAT,                \
                  BOOL *))d2d_geometry_fill_contains,                                  \
      (HRESULT(*)(T *, const D2D1_MATRIX_3X2_F *, FLOAT, FLOAT *))d2d_geometry_area,   \
      (HRESULT(*)(T *, const D2D1_MATRIX_3X2_F *, FLOAT, FLOAT *))d2d_geometry_length, \
      (HRESULT(*)(T *, FLOAT, ID2D1StrokeStyle *, const D2D1_MATRIX_3X2_F *, FLOAT,    \
                  D2D1_RECT_F *))d2d_wide_bounds,                                      \
      (HRESULT(*)(T *, ID2D1Geometry *, const D2D1_MATRIX_3X2_F *, FLOAT,              \
                  D2D1_GEOMETRY_RELATION *))d2d_compare,                               \
      (HRESULT(*)(T *, D2D1_GEOMETRY_SIMPLIFICATION_OPTION, const D2D1_MATRIX_3X2_F *, \
                  FLOAT, ID2D1SimplifiedGeometrySink *))d2d_simplify,                  \
      (HRESULT(*)(T *, const D2D1_MATRIX_3X2_F *, FLOAT,                               \
                  ID2D1TessellationSink *))d2d_tessellate,                             \
      (HRESULT(*)(T *, ID2D1Geometry *, D2D1_COMBINE_MODE, const D2D1_MATRIX_3X2_F *,  \
                  FLOAT, ID2D1SimplifiedGeometrySink *))d2d_combine,                   \
      (HRESULT(*)(T *, const D2D1_MATRIX_3X2_F *, FLOAT,                               \
                  ID2D1SimplifiedGeometrySink *))d2d_boundary,                         \
      (HRESULT(*)(T *, FLOAT, const D2D1_MATRIX_3X2_F *, FLOAT, D2D1_POINT_2F *,       \
                  D2D1_POINT_2F *))d2d_point_at,                                       \
      (HRESULT(*)(T *, FLOAT, ID2D1StrokeStyle *, const D2D1_MATRIX_3X2_F *, FLOAT,    \
                  ID2D1SimplifiedGeometrySink *))d2d_widen

#include "paths.h"

static const ID2D1RectangleGeometryVtbl d2d_rectangle_methods = {
    D2D_GEOMETRY_TABLE(ID2D1RectangleGeometry),
    (void (*)(ID2D1RectangleGeometry *, D2D1_RECT_F *))d2d_geometry_rect};
static const ID2D1RoundedRectangleGeometryVtbl d2d_rounded_methods = {
    D2D_GEOMETRY_TABLE(ID2D1RoundedRectangleGeometry),
    (void (*)(ID2D1RoundedRectangleGeometry *,
              D2D1_ROUNDED_RECT *))d2d_geometry_rounded};
static const ID2D1EllipseGeometryVtbl d2d_ellipse_methods = {
    D2D_GEOMETRY_TABLE(ID2D1EllipseGeometry),
    (void (*)(ID2D1EllipseGeometry *, D2D1_ELLIPSE *))d2d_geometry_ellipse};
static const IID *const d2d_rectangle_iids[] = {&IID_ID2D1Resource, &IID_ID2D1Geometry,
                                                &IID_ID2D1RectangleGeometry, NULL};
static const IID *const d2d_rounded_iids[] = {&IID_ID2D1Resource, &IID_ID2D1Geometry,
                                              &IID_ID2D1RoundedRectangleGeometry, NULL};
static const IID *const d2d_ellipse_iids[] = {&IID_ID2D1Resource, &IID_ID2D1Geometry,
                                              &IID_ID2D1EllipseGeometry, NULL};

/* Retain the immediate source for COM callers. Cache the combined matrix so
 * nested views cost one transform per outline regardless of their depth. */
typedef struct {
  D2dGeometry geometry;
  ID2D1Geometry *source;
  D2D1_MATRIX_3X2_F transform, combined;
} D2dTransformed;

D2D_API void d2d_transformed_destroy(void *self) {
  d2d_release(((D2dTransformed *)self)->source);
  d2d_resource_destroy(self);
}

D2D_API void d2d_transformed_source(ID2D1TransformedGeometry *self,
                                    ID2D1Geometry **out) {
  *out = ((D2dTransformed *)self)->source;
  d2d_add_ref(*out);
}

D2D_API void d2d_transformed_matrix(ID2D1TransformedGeometry *self,
                                    D2D1_MATRIX_3X2_F *out) {
  *out = ((D2dTransformed *)self)->transform;
}

static const ID2D1TransformedGeometryVtbl d2d_transformed_methods = {
    D2D_GEOMETRY_TABLE(ID2D1TransformedGeometry), d2d_transformed_source,
    d2d_transformed_matrix};
static const IID *const d2d_transformed_iids[] = {
    &IID_ID2D1Resource, &IID_ID2D1Geometry, &IID_ID2D1TransformedGeometry, NULL};

D2D_API HRESULT d2d_factory_transformed(ID2D1Factory *f, ID2D1Geometry *source,
                                        const D2D1_MATRIX_3X2_F *m,
                                        ID2D1TransformedGeometry **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!source || !m) {
    return E_INVALIDARG;
  }
  D2dGeometry *src = (D2dGeometry *)source;
  if (src->resource.factory != f) {
    return D2DERR_WRONG_FACTORY;
  }
  D2dTransformed *g = (D2dTransformed *)d2d_object(sizeof *g, &d2d_transformed_methods,
                                                   d2d_transformed_iids);
  if (!g) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&g->geometry.resource, f);
  g->geometry.resource.base.destroy = d2d_transformed_destroy;
  g->source = source;
  d2d_add_ref(source);
  g->transform = *m;
  g->combined = d2d_geometry_matrix(src, m);
  g->geometry.local = &g->combined;
  g->geometry.shape = src->shape;
  g->geometry.path = src->path;
  *out = (ID2D1TransformedGeometry *)g;
  return S_OK;
}

#include "state.h"
#include "strokes.h"

/* Render targets. */
D2D_API D2dTarget *d2d_target(ID2D1RenderTarget *t) {
  return (D2dTarget *)t;
}

D2D_API D2D1_MATRIX_3X2_F d2d_device_matrix(const D2dTarget *t) {
  D2D1_MATRIX_3X2_F dpi = {t->dpi_x / 96.0f, 0, 0, t->dpi_y / 96.0f, 0, 0};
  return d2d_multiply(&t->state.transform, &dpi);
}

#include "bitmap.h"
#include "brushes.h"

D2D_API void d2d_premultiply(const D2dBrush *b, double *bgra) {
  double a = b->color.a * b->opacity;
  a = a < 0 ? 0 : a > 1 ? 1 : a;
  bgra[0] = b->color.b * a;
  bgra[1] = b->color.g * a;
  bgra[2] = b->color.r * a;
  bgra[3] = a;
}

/* An opaque rectangle on whole pixel boundaries has no partial coverage.
 * Keep transformed edges and the active clip in device coordinates. */
D2D_API int d2d_fill_solid_box(D2dTarget *t, const D2dShape *s,
                               const D2D1_MATRIX_3X2_F *m, const double *color) {
  if (m->_12 != 0 || m->_21 != 0 || color[3] != 1) {
    return 0;
  }
  double x0, y0, x1, y1;
  d2d_apply(m, s->x0, s->y0, &x0, &y0);
  d2d_apply(m, s->x1, s->y1, &x1, &y1);
  const D2dClip *clip = &t->clip[t->clips];
  if (x0 != floor(x0) || x1 != floor(x1) || y0 != floor(y0) || y1 != floor(y1)) {
    return 0;
  }
  double left = fmax(fmin(x0, x1), clip->x0), right = fmin(fmax(x0, x1), clip->x1);
  double top = fmax(fmin(y0, y1), clip->y0), bottom = fmin(fmax(y0, y1), clip->y1);
  if (left >= right || top >= bottom) {
    return 1;
  }
  if (left != floor(left) || right != floor(right) || top != floor(top) ||
      bottom != floor(bottom)) {
    return 0;
  }
  BYTE pixel[4];
  d2d_pack_bgra(pixel, color);
  for (int y = (int)top; y < (int)bottom; y++) {
    BYTE *row = t->surface.pixels + (size_t)y * t->surface.stride;
    for (int x = (int)left; x < (int)right; x++) {
      memcpy(row + 4 * x, pixel, 4);
    }
  }
  return 1;
}

D2D_API int d2d_prepare_paint(D2dPaint *paint, ID2D1Brush *brush,
                              const D2D1_MATRIX_3X2_F *m) {
  D2dBrush *base = (D2dBrush *)brush;
  if (base->kind == D2D_BRUSH_SOLID) {
    d2d_premultiply(base, paint->solid);
    return 1;
  }
  paint->brush = brush;
  paint->inverse = d2d_multiply(&base->transform, m);
  return D2D1InvertMatrix(&paint->inverse);
}

D2D_API void d2d_fill_opacity_mask(ID2D1RenderTarget *self, ID2D1Bitmap *bitmap,
                                   ID2D1Brush *brush, D2D1_OPACITY_MASK_CONTENT content,
                                   const D2D1_RECT_F *dest, const D2D1_RECT_F *source) {
  D2dTarget *t = d2d_target(self);
  if (t->state.antialiasMode != D2D1_ANTIALIAS_MODE_ALIASED) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
    return;
  }
  if (content != D2D1_OPACITY_MASK_CONTENT_GRAPHICS) {
    d2d_target_error(t, E_NOTIMPL);
    return;
  }
  D2dPaint paint = {0};
  D2D1_MATRIX_3X2_F m = d2d_device_matrix(t);
  if (brush && d2d_prepare_paint(&paint, brush, &m)) {
    d2d_bitmap_paint(self, bitmap, dest, 1, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                     source, &paint);
  }
}

/* Geometry transforms precede stroking. Offset the transformed contour by
 * half the pen width, then apply the target transform to the joined edges. */
D2D_API int d2d_transformed_stroke(D2dPolygon *p, const D2dShape *shape,
                                   const D2D1_MATRIX_3X2_F *local,
                                   const D2D1_MATRIX_3X2_F *world, double width) {
  if (shape->kind == D2D_SHAPE_RECT) {
    // Pull perpendicular distances back through the two transformed axes.
    // The inner contour disappears once opposite stroke edges meet.
    double a = local->_11, b = local->_12, c = local->_21, d = local->_22;
    double det = fabs(a * d - b * c);
    if (det == 0) {
      return 1;
    }
    double dx = 0.5 * width * sqrt(c * c + d * d) / det,
           dy = 0.5 * width * sqrt(a * a + b * b) / det;
    D2D1_MATRIX_3X2_F m = d2d_multiply(local, world);
    for (int inner = 0; inner < 2; inner++) {
      D2dShape box = *shape;
      box.x0 -= dx;
      box.x1 += dx;
      box.y0 -= dy;
      box.y1 += dy;
      if (box.x0 >= box.x1 || box.y0 >= box.y1) {
        break;
      }
      if (!d2d_contour(p, &box, &m, inner, 0)) {
        return 0;
      }
      dx = -dx;
      dy = -dy;
    }
    return 1;
  }
  D2dPolygon path = {0};
  int ok = d2d_contour(&path, shape, local, 0, 1);
  if (!ok) {
    d2d_polygon_free(&path);
    return 0;
  }
  int n = path.count;
  for (int side = 0; side < 2 && ok; side++) {
    for (int k = 0; k < n && ok; k++) {
      int i = side ? n - 1 - k : k;
      const double *v = path.xy + 2 * i, *prev = path.xy + 2 * ((i + n - 1) % n),
                   *next = path.xy + 2 * ((i + 1) % n);
      double ax = v[0] - prev[0], ay = v[1] - prev[1], bx = next[0] - v[0],
             by = next[1] - v[1];
      double a = sqrt(ax * ax + ay * ay), b = sqrt(bx * bx + by * by);
      if (!a || !b) {
        continue;
      }
      ax /= a;
      ay /= a;
      bx /= b;
      by /= b;
      double den = 1 + ax * bx + ay * by;
      if (den <= 0) {
        continue;
      }
      double d = (side ? -0.5 : 0.5) * width / den;
      ok = d2d_polygon_point(p, world, v[0] + d * (ay + by), v[1] - d * (ax + bx));
    }
    if (ok) {
      ok = d2d_polygon_close(p);
    }
  }
  d2d_polygon_free(&path);
  return ok;
}

D2D_API void d2d_paint_local(ID2D1RenderTarget *self, const D2dShape *shape,
                             const D2D1_MATRIX_3X2_F *local, ID2D1Brush *brush,
                             int stroke, double width) {
  D2dTarget *t = d2d_target(self);
  if (!t->drawing) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
    return;
  }
  if (!brush) {
    return;
  }
  D2D1_MATRIX_3X2_F m = d2d_device_matrix(t);
  D2dPolygon p = {0};
  D2dPaint paint = {0};
  if (!d2d_prepare_paint(&paint, brush, &m)) {
    return;
  }
  D2D1_MATRIX_3X2_F world = m;
  if (local) {
    m = d2d_multiply(local, &world);
  }
  if (!paint.brush && !stroke && shape->kind == D2D_SHAPE_RECT &&
      d2d_fill_solid_box(t, shape, &m, paint.solid)) {
    return;
  }
  int ok = local && stroke ? d2d_transformed_stroke(&p, shape, local, &world, width)
                           : d2d_outline(&p, shape, &m, stroke, width, 0);
  if (!ok || !d2d_fill_polygon(&t->surface, &p, &paint, &t->clip[t->clips],
                               t->state.antialiasMode == D2D1_ANTIALIAS_MODE_ALIASED)) {
    d2d_target_error(t, E_OUTOFMEMORY);
  }
  d2d_polygon_free(&p);
}

D2D_API void d2d_paint(ID2D1RenderTarget *self, const D2dShape *shape,
                       ID2D1Brush *brush, int stroke, double width) {
  d2d_paint_local(self, shape, NULL, brush, stroke, width);
}

D2D_API D2dShape d2d_box(int kind, const D2D1_RECT_F *r, double rx, double ry) {
  D2dShape s = {kind, r->left, r->top, r->right, r->bottom, rx, ry};
  return s;
}

D2D_API D2dShape d2d_oval(const D2D1_ELLIPSE *e) {
  D2dShape s = {D2D_SHAPE_ELLIPSE,
                e->point.x - e->radiusX,
                e->point.y - e->radiusY,
                e->point.x + e->radiusX,
                e->point.y + e->radiusY,
                e->radiusX,
                e->radiusY};
  return s;
}

#include "dc.h"

D2D_API HRESULT d2d_target_query(ID2D1RenderTarget *t, REFIID riid, void **o) {
  if (o && d2d_target(t)->gdi_compatible &&
      d2d_guid_equal(riid, &IID_ID2D1GdiInteropRenderTarget)) {
    D2dTarget *target = d2d_target(t);
    target->interop.owner = t;
    target->interop.iface.lpVtbl = &d2d_interop_methods;
    *o = &target->interop.iface;
    d2d_add_ref(t);
    return S_OK;
  }
  return d2d_query(t, riid, o);
}

D2D_API ULONG d2d_target_add_ref(ID2D1RenderTarget *t) {
  return d2d_add_ref(t);
}

D2D_API ULONG d2d_target_release(ID2D1RenderTarget *t) {
  return d2d_release(t);
}

D2D_API void d2d_target_factory(ID2D1RenderTarget *t, ID2D1Factory **f) {
  d2d_get_factory(t, f);
}

D2D_API HRESULT d2d_target_brush(ID2D1RenderTarget *self, const D2D1_COLOR_F *color,
                                 const D2D1_BRUSH_PROPERTIES *properties,
                                 ID2D1SolidColorBrush **brush) {
  if (!color || !brush) {
    return E_INVALIDARG;
  }
  D2dBrush *b = (D2dBrush *)d2d_object(sizeof *b, &d2d_brush_methods, d2d_brush_iids);
  if (!b) {
    return E_OUTOFMEMORY;
  }
  d2d_init_brush(b, self, properties);
  b->color = *color;
  *brush = (ID2D1SolidColorBrush *)b;
  return S_OK;
}

D2D_API void d2d_target_line(ID2D1RenderTarget *t, D2D1_POINT_2F p0, D2D1_POINT_2F p1,
                             ID2D1Brush *brush, FLOAT width, ID2D1StrokeStyle *style) {
  (void)style;
  D2dShape s = {D2D_SHAPE_LINE, p0.x, p0.y, p1.x, p1.y, 0, 0};
  d2d_paint(t, &s, brush, 1, width);
}

D2D_API void d2d_target_draw_rect(ID2D1RenderTarget *t, const D2D1_RECT_F *r,
                                  ID2D1Brush *brush, FLOAT width,
                                  ID2D1StrokeStyle *style) {
  (void)style;
  D2dShape s = d2d_box(D2D_SHAPE_RECT, r, 0, 0);
  d2d_paint(t, &s, brush, 1, width);
}

D2D_API void d2d_target_fill_rect(ID2D1RenderTarget *t, const D2D1_RECT_F *r,
                                  ID2D1Brush *brush) {
  D2dShape s = d2d_box(D2D_SHAPE_RECT, r, 0, 0);
  d2d_paint(t, &s, brush, 0, 0);
}

D2D_API void d2d_target_draw_rounded(ID2D1RenderTarget *t, const D2D1_ROUNDED_RECT *r,
                                     ID2D1Brush *brush, FLOAT width,
                                     ID2D1StrokeStyle *style) {
  (void)style;
  D2dShape s = d2d_box(D2D_SHAPE_ROUNDED, &r->rect, r->radiusX, r->radiusY);
  d2d_paint(t, &s, brush, 1, width);
}

D2D_API void d2d_target_fill_rounded(ID2D1RenderTarget *t, const D2D1_ROUNDED_RECT *r,
                                     ID2D1Brush *brush) {
  D2dShape s = d2d_box(D2D_SHAPE_ROUNDED, &r->rect, r->radiusX, r->radiusY);
  d2d_paint(t, &s, brush, 0, 0);
}

D2D_API void d2d_target_draw_ellipse(ID2D1RenderTarget *t, const D2D1_ELLIPSE *e,
                                     ID2D1Brush *brush, FLOAT width,
                                     ID2D1StrokeStyle *style) {
  (void)style;
  D2dShape s = d2d_oval(e);
  d2d_paint(t, &s, brush, 1, width);
}

D2D_API void d2d_target_fill_ellipse(ID2D1RenderTarget *t, const D2D1_ELLIPSE *e,
                                     ID2D1Brush *brush) {
  D2dShape s = d2d_oval(e);
  d2d_paint(t, &s, brush, 0, 0);
}

#include "mesh.h"

D2D_API void d2d_target_draw_geometry(ID2D1RenderTarget *t, ID2D1Geometry *g,
                                      ID2D1Brush *brush, FLOAT width,
                                      ID2D1StrokeStyle *style) {
  (void)style;
  if (g) {
    if (((D2dGeometry *)g)->path) {
      if (width > 0) {
        d2d_paint_path(t, g, brush, width);
      }
      return;
    }
    d2d_paint_local(t, &((D2dGeometry *)g)->shape, ((D2dGeometry *)g)->local, brush, 1,
                    width);
  }
}

D2D_API void d2d_target_fill_geometry(ID2D1RenderTarget *t, ID2D1Geometry *g,
                                      ID2D1Brush *brush, ID2D1Brush *opacity) {
  if (opacity) {
    d2d_target_error(d2d_target(t), E_NOTIMPL);
    return;
  }
  if (g) {
    if (((D2dGeometry *)g)->path) {
      d2d_paint_path(t, g, brush, 0);
      return;
    }
    d2d_paint_local(t, &((D2dGeometry *)g)->shape, ((D2dGeometry *)g)->local, brush, 0,
                    0);
  }
}

D2D_API void d2d_target_set_transform(ID2D1RenderTarget *t,
                                      const D2D1_MATRIX_3X2_F *m) {
  d2d_target(t)->state.transform = *m;
}

D2D_API void d2d_target_get_transform(ID2D1RenderTarget *t, D2D1_MATRIX_3X2_F *m) {
  *m = d2d_target(t)->state.transform;
}

D2D_API void d2d_target_set_antialias(ID2D1RenderTarget *t, D2D1_ANTIALIAS_MODE mode) {
  d2d_target(t)->state.antialiasMode = mode;
}

D2D_API D2D1_ANTIALIAS_MODE d2d_target_get_antialias(ID2D1RenderTarget *t) {
  return d2d_target(t)->state.antialiasMode;
}

D2D_API void d2d_target_set_text_antialias(ID2D1RenderTarget *t,
                                           D2D1_TEXT_ANTIALIAS_MODE mode) {
  d2d_target(t)->state.textAntialiasMode = mode;
}

D2D_API D2D1_TEXT_ANTIALIAS_MODE d2d_target_get_text_antialias(ID2D1RenderTarget *t) {
  return d2d_target(t)->state.textAntialiasMode;
}

D2D_API void d2d_target_set_tags(ID2D1RenderTarget *t, D2D1_TAG a, D2D1_TAG b) {
  d2d_target(t)->state.tag1 = a;
  d2d_target(t)->state.tag2 = b;
}

D2D_API void d2d_target_get_tags(ID2D1RenderTarget *t, D2D1_TAG *a, D2D1_TAG *b) {
  if (a) {
    *a = d2d_target(t)->state.tag1;
  }
  if (b) {
    *b = d2d_target(t)->state.tag2;
  }
}

D2D_API void d2d_target_push_clip(ID2D1RenderTarget *self, const D2D1_RECT_F *r,
                                  D2D1_ANTIALIAS_MODE mode) {
  D2dTarget *t = d2d_target(self);
  if (t->clips == D2D_CLIP_DEPTH) {
    d2d_target_error(t, E_OUTOFMEMORY);
    return;
  }
  D2D1_MATRIX_3X2_F m = d2d_device_matrix(t);
  double l = 1e300, top = 1e300, right = -1e300, bottom = -1e300;
  for (int corner = 0; corner < 4; corner++) {
    double x, y;
    d2d_apply(&m, corner & 1 ? r->right : r->left, corner & 2 ? r->bottom : r->top, &x,
              &y);
    l = x < l ? x : l;
    top = y < top ? y : top;
    right = x > right ? x : right;
    bottom = y > bottom ? y : bottom;
  }
  if (mode == D2D1_ANTIALIAS_MODE_ALIASED) { /* snap edges to pixel centres */
    l = floor(l + 0.5);
    top = floor(top + 0.5);
    right = floor(right + 0.5);
    bottom = floor(bottom + 0.5);
  }
  D2dClip outer = t->clip[t->clips], c = {l, top, right, bottom};
  c.x0 = c.x0 > outer.x0 ? c.x0 : outer.x0;
  c.y0 = c.y0 > outer.y0 ? c.y0 : outer.y0;
  c.x1 = c.x1 < outer.x1 ? c.x1 : outer.x1;
  c.y1 = c.y1 < outer.y1 ? c.y1 : outer.y1;
  c.x1 = c.x1 > c.x0 ? c.x1 : c.x0;
  c.y1 = c.y1 > c.y0 ? c.y1 : c.y0;
  t->clip[++t->clips] = c;
}

#include "layers.h"

D2D_API void d2d_target_pop_clip(ID2D1RenderTarget *self) {
  D2dTarget *t = d2d_target(self);
  if (!t->clips || (t->layers && t->layers->depth == t->clips)) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
    return;
  }
  t->clips--;
}

D2D_API void d2d_target_clear(ID2D1RenderTarget *self, const D2D1_COLOR_F *color) {
  D2dTarget *t = d2d_target(self);
  if (!t->drawing) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
    return;
  }
  D2D1_COLOR_F c = color ? *color : (D2D1_COLOR_F){0, 0, 0, 0};
  double a = c.a < 0 ? 0 : c.a > 1 ? 1 : c.a;
  double bgra[4] = {c.b * a, c.g * a, c.r * a, a};
  const D2dClip *clip = &t->clip[t->clips];
  if (clip->x0 >= clip->x1 || clip->y0 >= clip->y1) {
    return;
  }
  int left = (int)clip->x0, right = (int)ceil(clip->x1), bottom = (int)ceil(clip->y1);
  BYTE pixel[4];
  d2d_pack_bgra(pixel, bgra);
  for (int y = (int)clip->y0; y < bottom; y++) {
    BYTE *row = t->surface.pixels + (size_t)y * t->surface.stride;
    // Whole pixels are overwritten. Only fractional edges need the old color.
    int start = (int)ceil(clip->x0), end = (int)clip->x1;
    if (y < clip->y0 || y + 1 > clip->y1) {
      end = start;
    }
    for (int x = left; x < right; x++) {
      if (x == start && start < end) {
        for (; x < end; x++) {
          memcpy(row + 4 * x, pixel, 4);
        }
        if (x == right) {
          break;
        }
      }
      double k = d2d_clip_coverage(clip, x, y, 0);
      for (int i = 0; k > 0 && i < 4; i++) {
        double v = bgra[i] * 255.0 * k + row[4 * x + i] * (1 - k);
        row[4 * x + i] = (BYTE)(v < 0 ? 0 : v > 255 ? 255 : v + 0.5);
      }
    }
  }
}

D2D_API void d2d_target_begin(ID2D1RenderTarget *self) {
  D2dTarget *t = d2d_target(self);
  if (t->drawing) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
  }
  if (t->dc_target && !t->bound) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
  }
  t->drawing = 1;
}

// Drawing is synchronous. Report and reset pending errors without ending the session.
D2D_API HRESULT d2d_flush(ID2D1RenderTarget *self, D2D1_TAG *a, D2D1_TAG *b) {
  D2dTarget *t = d2d_target(self);
  HRESULT hr = t->error;
  t->error = S_OK;
  if (a) {
    *a = FAILED(hr) ? t->error_tag1 : 0;
  }
  if (b) {
    *b = FAILED(hr) ? t->error_tag2 : 0;
  }
  return hr;
}

D2D_API HRESULT d2d_target_end(ID2D1RenderTarget *self, D2D1_TAG *tag1,
                               D2D1_TAG *tag2) {
  D2dTarget *t = d2d_target(self);
  if (!t->drawing) {
    d2d_target_error(t, D2DERR_WRONG_STATE);
  } else if (t->clips) {
    d2d_target_error(t, t->layers ? D2DERR_PUSH_POP_UNBALANCED : D2DERR_WRONG_STATE);
    while (t->layers) {
      d2d_drop_layer(t);
    }
    t->clips = 0;
  }
  if (t->acquired) {
    d2d_dc_drop(t);
    d2d_target_error(t, D2DERR_WRONG_STATE);
  }
  if (t->bound && SUCCEEDED(t->error)) {
    d2d_target_error(t, d2d_dc_present(t));
  }
  if (t->window && SUCCEEDED(t->error)) {
    D2dSurface v = t->surface;
    d2d_target_error(t, t->window->present(t->window->context, v.pixels, v.width,
                                           v.height, v.stride, t->present_options));
  }
  t->drawing = 0;
  return d2d_flush(self, tag1, tag2);
}

D2D_API D2D1_PIXEL_FORMAT *d2d_target_format(ID2D1RenderTarget *t,
                                             D2D1_PIXEL_FORMAT *f) {
  f->format = DXGI_FORMAT_B8G8R8A8_UNORM;
  f->alphaMode =
      d2d_target(t)->alpha ? d2d_target(t)->alpha : D2D1_ALPHA_MODE_PREMULTIPLIED;
  return f;
}

D2D_API void d2d_target_set_dpi(ID2D1RenderTarget *self, FLOAT x, FLOAT y) {
  D2dTarget *t = d2d_target(self);
  if (x == 0 && y == 0) {
    x = y = 96.0f;
  }
  if (x > 0 && y > 0) {
    t->dpi_x = x;
    t->dpi_y = y;
  }
}

D2D_API void d2d_target_get_dpi(ID2D1RenderTarget *t, FLOAT *x, FLOAT *y) {
  *x = d2d_target(t)->dpi_x;
  *y = d2d_target(t)->dpi_y;
}

D2D_API D2D1_SIZE_F *d2d_target_size(ID2D1RenderTarget *self, D2D1_SIZE_F *size) {
  D2dTarget *t = d2d_target(self);
  size->width = t->surface.width * 96.0f / t->dpi_x;
  size->height = t->surface.height * 96.0f / t->dpi_y;
  return size;
}

D2D_API D2D1_SIZE_U *d2d_target_pixel_size(ID2D1RenderTarget *self, D2D1_SIZE_U *size) {
  D2dTarget *t = d2d_target(self);
  size->width = (UINT32)t->surface.width;
  size->height = (UINT32)t->surface.height;
  return size;
}

D2D_API void d2d_target_destroy(void *self) {
  D2dTarget *t = (D2dTarget *)self;
  while (t->layers) {
    d2d_drop_layer(t);
  }
  d2d_dc_drop(t);
  if (t->shared) {
    IDXGISurface_Release(t->shared);
  }
  if (t->dc_target || t->window) {
    free(t->surface.pixels);
  }
  d2d_replace_params(&t->params, NULL);
  if (t->backing) {
    d2d_release(t->backing);
  }
  if (t->bitmap) {
    d2d_release(t->bitmap);
  }
  d2d_resource_destroy(self);
}

static const IID IID_ID2D1BitmapRenderTarget = {
    0x2cd90695, 0x12e2, 0x11dc, {0x9f, 0xed, 0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
static const IID *const d2d_offscreen_iids[] = {
    &IID_ID2D1Resource, &IID_ID2D1RenderTarget, &IID_ID2D1BitmapRenderTarget, NULL};

D2D_API HRESULT d2d_compatible(ID2D1RenderTarget *self, const D2D1_SIZE_F *dips,
                               const D2D1_SIZE_U *px, const D2D1_PIXEL_FORMAT *format,
                               D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS options,
                               ID2D1BitmapRenderTarget **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (options != D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS_NONE) {
    return E_NOTIMPL;
  }
  D2dTarget *parent = d2d_target(self);
  D2D1_SIZE_U size = {parent->surface.width, parent->surface.height};
  D2D1_BITMAP_PROPERTIES props = {
      {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED},
      parent->dpi_x,
      parent->dpi_y};
  if (format) {
    props.pixelFormat = *format;
  }
  if (px) {
    size = *px;
  }
  if (dips) {
    if (!(dips->width > 0 && dips->height > 0)) {
      return E_INVALIDARG;
    }
    if (!px) {
      double w = ceil(dips->width * props.dpiX / 96),
             h = ceil(dips->height * props.dpiY / 96);
      if (!(w <= 0x1fffffff && h <= 0x1fffffff)) {
        return E_INVALIDARG;
      }
      size.width = (UINT32)w;
      size.height = (UINT32)h;
    }
    props.dpiX = 96.0f * size.width / dips->width;
    props.dpiY = 96.0f * size.height / dips->height;
  }
  if (size.width > 0x1fffffff) {
    return E_INVALIDARG;
  }
  ID2D1Bitmap *backing = NULL;
  HRESULT hr = d2d_create_bitmap(self, size, NULL, 0, &props, &backing);
  if (FAILED(hr)) {
    return hr;
  }
  D2dTarget *t = (D2dTarget *)d2d_object(sizeof *t, self->lpVtbl, d2d_offscreen_iids);
  if (!t) {
    d2d_release(backing);
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&t->resource, parent->resource.factory);
  t->resource.base.destroy = d2d_target_destroy;
  t->backing = backing;
  t->surface = (D2dSurface){((D2dBitmap *)backing)->data, (int)size.width,
                            (int)size.height, (int)(size.width * 4)};
  t->state.transform = d2d_identity;
  t->dpi_x = props.dpiX;
  t->dpi_y = props.dpiY;
  t->clip[0] = (D2dClip){0, 0, size.width, size.height};
  *out = (ID2D1BitmapRenderTarget *)t;
  return S_OK;
}

D2D_API HRESULT d2d_get_bitmap(ID2D1BitmapRenderTarget *self, ID2D1Bitmap **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = d2d_target(self)->backing;
  if (!*out) {
    return E_NOINTERFACE;
  }
  d2d_add_ref(*out);
  return S_OK;
}

D2D_API UINT32 d2d_max_bitmap(ID2D1RenderTarget *t) {
  (void)t;
  return D2D_MAX_BITMAP_SIZE;
}

D2D_API BOOL d2d_supported(ID2D1RenderTarget *t,
                           const D2D1_RENDER_TARGET_PROPERTIES *p) {
  (void)t;
  return p &&
         (p->type == D2D1_RENDER_TARGET_TYPE_DEFAULT ||
          p->type == D2D1_RENDER_TARGET_TYPE_SOFTWARE) &&
         (p->pixelFormat.format == DXGI_FORMAT_UNKNOWN ||
          p->pixelFormat.format == DXGI_FORMAT_B8G8R8A8_UNORM) &&
         (p->pixelFormat.alphaMode == D2D1_ALPHA_MODE_UNKNOWN ||
          p->pixelFormat.alphaMode == D2D1_ALPHA_MODE_PREMULTIPLIED ||
          p->pixelFormat.alphaMode == D2D1_ALPHA_MODE_IGNORE);
}

#include "drawtext.h"
D2D_API D2D1_WINDOW_STATE d2d_check_window(ID2D1HwndRenderTarget *);
D2D_API HRESULT d2d_window_resize(ID2D1HwndRenderTarget *, const D2D1_SIZE_U *);
D2D_API HWND d2d_get_hwnd(ID2D1HwndRenderTarget *);
static const ID2D1RenderTargetVtbl d2d_target_methods = {d2d_target_query,
                                                         d2d_target_add_ref,
                                                         d2d_target_release,
                                                         d2d_target_factory,
                                                         d2d_create_bitmap,
                                                         d2d_wic_bitmap,
                                                         d2d_draw_bitmap,
                                                         d2d_create_stops,
                                                         d2d_create_linear,
                                                         d2d_create_radial,
                                                         d2d_shared_bitmap,
                                                         d2d_fill_opacity_mask,
                                                         d2d_create_layer,
                                                         d2d_push_layer,
                                                         d2d_pop_layer,
                                                         d2d_create_tile,
                                                         d2d_target_brush,
                                                         d2d_target_line,
                                                         d2d_target_draw_rect,
                                                         d2d_target_fill_rect,
                                                         d2d_target_draw_rounded,
                                                         d2d_target_fill_rounded,
                                                         d2d_target_draw_ellipse,
                                                         d2d_target_fill_ellipse,
                                                         d2d_target_draw_geometry,
                                                         d2d_target_fill_geometry,
                                                         d2d_target_set_transform,
                                                         d2d_target_get_transform,
                                                         d2d_target_set_antialias,
                                                         d2d_target_get_antialias,
                                                         d2d_target_set_text_antialias,
                                                         d2d_target_get_text_antialias,
                                                         d2d_target_set_params,
                                                         d2d_target_get_params,
                                                         d2d_save,
                                                         d2d_restore,
                                                         d2d_target_set_tags,
                                                         d2d_target_get_tags,
                                                         d2d_target_push_clip,
                                                         d2d_target_pop_clip,
                                                         d2d_target_clear,
                                                         d2d_target_begin,
                                                         d2d_target_end,
                                                         d2d_target_format,
                                                         d2d_target_set_dpi,
                                                         d2d_target_get_dpi,
                                                         d2d_target_size,
                                                         d2d_target_pixel_size,
                                                         d2d_compatible,
                                                         d2d_flush,
                                                         d2d_get_bitmap,
                                                         d2d_create_mesh,
                                                         d2d_fill_mesh,
                                                         d2d_max_bitmap,
                                                         d2d_supported,
                                                         d2d_text_glyph,
                                                         d2d_text_layout,
                                                         d2d_text,
                                                         d2d_bind_dc,
                                                         d2d_check_window,
                                                         d2d_window_resize,
                                                         d2d_get_hwnd};
static const IID *const d2d_target_iids[] = {&IID_ID2D1Resource, &IID_ID2D1RenderTarget,
                                             NULL};

#include "presentation.h"

/* Factory. */
D2D_API HRESULT d2d_factory_query(ID2D1Factory *f, REFIID riid, void **o) {
  return d2d_query(f, riid, o);
}

D2D_API ULONG d2d_factory_add_ref(ID2D1Factory *f) {
  return d2d_add_ref(f);
}

D2D_API ULONG d2d_factory_release(ID2D1Factory *f) {
  return d2d_release(f);
}

D2D_API HRESULT d2d_factory_reload(ID2D1Factory *f) {
  (void)f;
  return S_OK;
}

D2D_API void d2d_factory_dpi(ID2D1Factory *f, FLOAT *x, FLOAT *y) {
  (void)f;
  *x = *y = 96.0f;
}

D2D_API HRESULT d2d_factory_geometry(ID2D1Factory *self, const void *methods,
                                     const IID *const *iids, D2dShape shape,
                                     void **geometry) {
  if (!geometry) {
    return E_INVALIDARG;
  }
  D2dGeometry *g = (D2dGeometry *)d2d_object(sizeof *g, methods, iids);
  if (!g) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&g->resource, self);
  g->shape = shape;
  *geometry = g;
  return S_OK;
}

D2D_API HRESULT d2d_factory_rectangle(ID2D1Factory *f, const D2D1_RECT_F *r,
                                      ID2D1RectangleGeometry **out) {
  if (!r) {
    return E_INVALIDARG;
  }
  HRESULT hr = d2d_factory_geometry(f, &d2d_rectangle_methods, d2d_rectangle_iids,
                                    d2d_box(D2D_SHAPE_RECT, r, 0, 0), (void **)out);
  if (SUCCEEDED(hr)) {
    ((D2dGeometry *)*out)->source.rect = *r;
  }
  return hr;
}

D2D_API HRESULT d2d_factory_rounded(ID2D1Factory *f, const D2D1_ROUNDED_RECT *r,
                                    ID2D1RoundedRectangleGeometry **out) {
  if (!r) {
    return E_INVALIDARG;
  }
  HRESULT hr = d2d_factory_geometry(
      f, &d2d_rounded_methods, d2d_rounded_iids,
      d2d_box(D2D_SHAPE_ROUNDED, &r->rect, r->radiusX, r->radiusY), (void **)out);
  if (SUCCEEDED(hr)) {
    ((D2dGeometry *)*out)->source = *r;
  }
  return hr;
}

D2D_API HRESULT d2d_factory_ellipse(ID2D1Factory *f, const D2D1_ELLIPSE *e,
                                    ID2D1EllipseGeometry **out) {
  if (!e) {
    return E_INVALIDARG;
  }
  HRESULT hr = d2d_factory_geometry(f, &d2d_ellipse_methods, d2d_ellipse_iids,
                                    d2d_oval(e), (void **)out);
  if (SUCCEEDED(hr)) {
    ((D2dGeometry *)*out)->ellipse = *e;
  }
  return hr;
}

D2D_API HRESULT d2d_factory_wic_target(ID2D1Factory *self, IWICBitmap *bitmap,
                                       const D2D1_RENDER_TARGET_PROPERTIES *p,
                                       ID2D1RenderTarget **out) {
  if (!bitmap || !p || !out) {
    return E_INVALIDARG;
  }
  *out = NULL;
  if (!d2d_supported(NULL, p)) {
    return (HRESULT)0x88982F80; /* D2DERR_UNSUPPORTED_PIXEL_FORMAT */
  }
  D2dTarget *t =
      (D2dTarget *)d2d_object(sizeof *t, &d2d_target_methods, d2d_target_iids);
  if (!t) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&t->resource, self);
  t->resource.base.destroy = d2d_target_destroy;
  D2dWicBitmap *b = (D2dWicBitmap *)bitmap;
  d2d_add_ref(bitmap);
  t->bitmap = bitmap;
  t->gdi_compatible = (p->usage & D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE) != 0;
  t->surface = (D2dSurface){b->pixels, (int)b->width, (int)b->height, (int)b->stride};
  t->state.transform = d2d_identity;
  t->dpi_x = t->dpi_y = 96.0f;
  d2d_target_set_dpi((ID2D1RenderTarget *)t, p->dpiX, p->dpiY);
  t->clip[0] = (D2dClip){0, 0, b->width, b->height};
  *out = (ID2D1RenderTarget *)t;
  return S_OK;
}

static const IID *const d2d_dc_iids[] = {&IID_ID2D1Resource, &IID_ID2D1RenderTarget,
                                         &IID_ID2D1DCRenderTarget, NULL};

D2D_API HRESULT d2d_create_dc(ID2D1Factory *f, const D2D1_RENDER_TARGET_PROPERTIES *p,
                              ID2D1DCRenderTarget **out) {
  if (!out) {
    return E_POINTER;
  }
  *out = NULL;
  if (!d2d_supported(NULL, p) || p->pixelFormat.format != DXGI_FORMAT_B8G8R8A8_UNORM ||
      !p->pixelFormat.alphaMode) {
    return E_INVALIDARG;
  }
  D2dTarget *t = (D2dTarget *)d2d_object(sizeof *t, &d2d_target_methods, d2d_dc_iids);
  if (!t) {
    return E_OUTOFMEMORY;
  }
  d2d_resource_init(&t->resource, f);
  t->resource.base.destroy = d2d_target_destroy;
  t->state.transform = d2d_identity;
  t->dc_target = TRUE;
  t->gdi_compatible = TRUE;
  t->alpha = p->pixelFormat.alphaMode;
  t->dpi_x = t->dpi_y = 96;
  d2d_target_set_dpi((ID2D1RenderTarget *)t, p->dpiX, p->dpiY);
  *out = (ID2D1DCRenderTarget *)t;
  return S_OK;
}

static const ID2D1FactoryVtbl d2d_factory_methods = {
    d2d_factory_query,        d2d_factory_add_ref,      d2d_factory_release,
    d2d_factory_reload,       d2d_factory_dpi,          d2d_factory_rectangle,
    d2d_factory_rounded,      d2d_factory_ellipse,      d2d_factory_transformed,
    d2d_factory_block,        d2d_factory_wic_target,   d2d_create_path,
    d2d_create_group,         d2d_create_style,         d2d_create_dc,
    d2d_create_window_target, d2d_create_surface_target};
static const IID *const d2d_factory_iids[] = {&IID_ID2D1Factory, NULL};

D2D_API HRESULT D2D1CreateFactory(D2D1_FACTORY_TYPE type, REFIID riid,
                                  const D2D1_FACTORY_OPTIONS *options, void **factory) {
  (void)options;
  if (!factory) {
    return E_POINTER;
  }
  *factory = NULL;
  if (type != D2D1_FACTORY_TYPE_SINGLE_THREADED &&
      type != D2D1_FACTORY_TYPE_MULTI_THREADED) {
    return E_INVALIDARG;
  }
  void *f = d2d_object(sizeof(D2dFactory), &d2d_factory_methods, d2d_factory_iids);
  if (!f) {
    return E_OUTOFMEMORY;
  }
  HRESULT hr = d2d_query(f, riid, factory);
  d2d_release(f);
  return hr;
}

#endif
