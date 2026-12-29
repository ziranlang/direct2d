/* Public C99 data types and COM identities. Interface pointers may be
 * exchanged independently of which methods the portable backend implements. */
#ifndef ZIRAN_D2D1_TYPES_H
#define ZIRAN_D2D1_TYPES_H
typedef struct ID2D1DCRenderTarget ID2D1DCRenderTarget;

struct ID2D1DCRenderTarget {
  const struct ID2D1DCRenderTargetVtbl *lpVtbl;
};

static const IID IID_ID2D1DCRenderTarget = {
    0x1c51bc64, 0xde61, 0x46fd, {0x98, 0x99, 0x63, 0xa5, 0xd8, 0xf0, 0x39, 0x50}};
typedef struct ID2D1GdiInteropRenderTarget ID2D1GdiInteropRenderTarget;

struct ID2D1GdiInteropRenderTarget {
  const struct ID2D1GdiInteropRenderTargetVtbl *lpVtbl;
};

static const IID IID_ID2D1GdiInteropRenderTarget = {
    0xe0db51c3, 0x6f77, 0x4bae, {0xb3, 0xd5, 0xe4, 0x75, 0x9, 0xb3, 0x58, 0x38}};
typedef struct ID2D1GeometryGroup ID2D1GeometryGroup;

struct ID2D1GeometryGroup {
  const struct ID2D1GeometryGroupVtbl *lpVtbl;
};

static const IID IID_ID2D1GeometryGroup = {
    0x2cd906a6, 0x12e2, 0x11dc, {0x9f, 0xed, 0x0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
typedef struct ID2D1GeometrySink ID2D1GeometrySink;

struct ID2D1GeometrySink {
  const struct ID2D1GeometrySinkVtbl *lpVtbl;
};

static const IID IID_ID2D1GeometrySink = {
    0x2cd9069f, 0x12e2, 0x11dc, {0x9f, 0xed, 0x0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
typedef struct ID2D1HwndRenderTarget ID2D1HwndRenderTarget;

struct ID2D1HwndRenderTarget {
  const struct ID2D1HwndRenderTargetVtbl *lpVtbl;
};
typedef struct ID2D1Mesh ID2D1Mesh;

struct ID2D1Mesh {
  const struct ID2D1MeshVtbl *lpVtbl;
};

static const IID IID_ID2D1Mesh = {
    0x2cd906c2, 0x12e2, 0x11dc, {0x9f, 0xed, 0x0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
typedef struct ID2D1PathGeometry ID2D1PathGeometry;

struct ID2D1PathGeometry {
  const struct ID2D1PathGeometryVtbl *lpVtbl;
};

static const IID IID_ID2D1PathGeometry = {
    0x2cd906a5, 0x12e2, 0x11dc, {0x9f, 0xed, 0x0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
typedef struct ID2D1SimplifiedGeometrySink ID2D1SimplifiedGeometrySink;

struct ID2D1SimplifiedGeometrySink {
  const struct ID2D1SimplifiedGeometrySinkVtbl *lpVtbl;
};

static const IID IID_ID2D1SimplifiedGeometrySink = {
    0x2cd9069e, 0x12e2, 0x11dc, {0x9f, 0xed, 0x0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};

struct ID2D1StrokeStyle {
  const struct ID2D1StrokeStyleVtbl *lpVtbl;
};

static const IID IID_ID2D1StrokeStyle = {
    0x2cd9069d, 0x12e2, 0x11dc, {0x9f, 0xed, 0x0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
typedef struct ID2D1TessellationSink ID2D1TessellationSink;

struct ID2D1TessellationSink {
  const struct ID2D1TessellationSinkVtbl *lpVtbl;
};

static const IID IID_ID2D1TessellationSink = {
    0x2cd906c1, 0x12e2, 0x11dc, {0x9f, 0xed, 0x0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};
#define D2D1_INVALID_TAG ((D2D1_TAG) - 1)
#define D2D1_ANTIALIAS_MODE_FORCE_DWORD (0xffffffff)

typedef enum { D2D1_ARC_SIZE_SMALL = 0, D2D1_ARC_SIZE_LARGE = 1 } D2D1_ARC_SIZE;

#define D2D1_ARC_SIZE_FORCE_DWORD 0xffffffffu
#define D2D1_BITMAP_INTERPOLATION_MODE_FORCE_DWORD (0xffffffff)

typedef enum {
  D2D1_CAP_STYLE_FLAT = 0,
  D2D1_CAP_STYLE_SQUARE = 1,
  D2D1_CAP_STYLE_ROUND = 2,
  D2D1_CAP_STYLE_TRIANGLE = 3
} D2D1_CAP_STYLE;

#define D2D1_CAP_STYLE_FORCE_DWORD 0xffffffffu

typedef enum {
  D2D1_COMBINE_MODE_UNION = 0,
  D2D1_COMBINE_MODE_INTERSECT = 1,
  D2D1_COMBINE_MODE_XOR = 2,
  D2D1_COMBINE_MODE_EXCLUDE = 3
} D2D1_COMBINE_MODE;

#define D2D1_COMBINE_MODE_FORCE_DWORD 0xffffffffu
#define D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS_FORCE_DWORD (0xffffffff)

typedef enum {
  D2D1_DASH_STYLE_SOLID = 0,
  D2D1_DASH_STYLE_DASH = 1,
  D2D1_DASH_STYLE_DOT = 2,
  D2D1_DASH_STYLE_DASH_DOT = 3,
  D2D1_DASH_STYLE_DASH_DOT_DOT = 4,
  D2D1_DASH_STYLE_CUSTOM = 5
} D2D1_DASH_STYLE;

#define D2D1_DASH_STYLE_FORCE_DWORD 0xffffffffu

typedef enum {
  D2D1_DC_INITIALIZE_MODE_COPY = 0,
  D2D1_DC_INITIALIZE_MODE_CLEAR = 1
} D2D1_DC_INITIALIZE_MODE;

#define D2D1_DC_INITIALIZE_MODE_FORCE_DWORD 0xffffffffu
#define D2D1_DEBUG_LEVEL_FORCE_DWORD (0xffffffff)

typedef enum {
  D2D1_DRAW_TEXT_OPTIONS_NO_SNAP = 0x00000001,
  D2D1_DRAW_TEXT_OPTIONS_CLIP = 0x00000002,
  D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT = 0x00000004,
  D2D1_DRAW_TEXT_OPTIONS_DISABLE_COLOR_BITMAP_SNAPPING = 0x00000008,
  D2D1_DRAW_TEXT_OPTIONS_NONE = 0x00000000
} D2D1_DRAW_TEXT_OPTIONS;

#define D2D1_DRAW_TEXT_OPTIONS_FORCE_DWORD 0xffffffffu
#define D2D1_EXTEND_MODE_FORCE_DWORD (0xffffffff)
#define D2D1_FACTORY_TYPE_FORCE_DWORD (0xffffffff)
#define D2D1_FEATURE_LEVEL_9 (0x9100)
#define D2D1_FEATURE_LEVEL_10 (0xa000)
#define D2D1_FEATURE_LEVEL_FORCE_DWORD (0xffffffff)

typedef enum {
  D2D1_FIGURE_BEGIN_FILLED = 0,
  D2D1_FIGURE_BEGIN_HOLLOW = 1
} D2D1_FIGURE_BEGIN;

#define D2D1_FIGURE_BEGIN_FORCE_DWORD 0xffffffffu

typedef enum { D2D1_FIGURE_END_OPEN = 0, D2D1_FIGURE_END_CLOSED = 1 } D2D1_FIGURE_END;

#define D2D1_FIGURE_END_FORCE_DWORD 0xffffffffu

typedef enum {
  D2D1_FILL_MODE_ALTERNATE = 0,
  D2D1_FILL_MODE_WINDING = 1
} D2D1_FILL_MODE;

#define D2D1_FILL_MODE_FORCE_DWORD 0xffffffffu
#define D2D1_GAMMA_FORCE_DWORD (0xffffffff)

typedef enum {
  D2D1_GEOMETRY_RELATION_UNKNOWN = 0,
  D2D1_GEOMETRY_RELATION_DISJOINT = 1,
  D2D1_GEOMETRY_RELATION_IS_CONTAINED = 2,
  D2D1_GEOMETRY_RELATION_CONTAINS = 3,
  D2D1_GEOMETRY_RELATION_OVERLAP = 4
} D2D1_GEOMETRY_RELATION;

#define D2D1_GEOMETRY_RELATION_FORCE_DWORD 0xffffffffu

typedef enum {
  D2D1_GEOMETRY_SIMPLIFICATION_OPTION_CUBICS_AND_LINES = 0,
  D2D1_GEOMETRY_SIMPLIFICATION_OPTION_LINES = 1
} D2D1_GEOMETRY_SIMPLIFICATION_OPTION;

#define D2D1_GEOMETRY_SIMPLIFICATION_OPTION_FORCE_DWORD 0xffffffffu
#define D2D1_LAYER_OPTIONS_FORCE_DWORD (0xffffffff)

typedef enum {
  D2D1_LINE_JOIN_MITER = 0,
  D2D1_LINE_JOIN_BEVEL = 1,
  D2D1_LINE_JOIN_ROUND = 2,
  D2D1_LINE_JOIN_MITER_OR_BEVEL = 3
} D2D1_LINE_JOIN;

#define D2D1_LINE_JOIN_FORCE_DWORD 0xffffffffu
#define D2D1_OPACITY_MASK_CONTENT_FORCE_DWORD (0xffffffff)

typedef enum {
  D2D1_PATH_SEGMENT_NONE = 0x00000000,
  D2D1_PATH_SEGMENT_FORCE_UNSTROKED = 0x00000001,
  D2D1_PATH_SEGMENT_FORCE_ROUND_LINE_JOIN = 0x00000002
} D2D1_PATH_SEGMENT;

#define D2D1_PATH_SEGMENT_FORCE_DWORD 0xffffffffu

typedef enum {
  D2D1_PRESENT_OPTIONS_NONE = 0x00000000,
  D2D1_PRESENT_OPTIONS_RETAIN_CONTENTS = 0x00000001,
  D2D1_PRESENT_OPTIONS_IMMEDIATELY = 0x00000002
} D2D1_PRESENT_OPTIONS;

#define D2D1_PRESENT_OPTIONS_FORCE_DWORD 0xffffffffu
#define D2D1_RENDER_TARGET_TYPE_FORCE_DWORD (0xffffffff)
#define D2D1_RENDER_TARGET_USAGE_FORCE_BITMAP_REMOTING (0x00000001)
#define D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE (0x00000002)
#define D2D1_RENDER_TARGET_USAGE_FORCE_DWORD (0xffffffff)

typedef enum {
  D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE = 0,
  D2D1_SWEEP_DIRECTION_CLOCKWISE = 1
} D2D1_SWEEP_DIRECTION;

#define D2D1_SWEEP_DIRECTION_FORCE_DWORD 0xffffffffu
#define D2D1_TEXT_ANTIALIAS_MODE_FORCE_DWORD (0xffffffff)

typedef enum {
  D2D1_WINDOW_STATE_NONE = 0x00000000,
  D2D1_WINDOW_STATE_OCCLUDED = 0x00000001
} D2D1_WINDOW_STATE;

#define D2D1_WINDOW_STATE_FORCE_DWORD 0xffffffffu

typedef struct {
  D2D1_POINT_2F point;
  D2D1_SIZE_F size;
  FLOAT rotationAngle;
  D2D1_SWEEP_DIRECTION sweepDirection;
  D2D1_ARC_SIZE arcSize;
} D2D1_ARC_SEGMENT;

typedef struct {
  D2D1_POINT_2F point1, point2, point3;
} D2D1_BEZIER_SEGMENT;

typedef struct {
  D2D1_POINT_2F point1, point2;
} D2D1_QUADRATIC_BEZIER_SEGMENT;

typedef struct {
  D2D1_POINT_2F point1, point2, point3;
} D2D1_TRIANGLE;

typedef struct {
  D2D1_CAP_STYLE startCap, endCap, dashCap;
  D2D1_LINE_JOIN lineJoin;
  FLOAT miterLimit;
  D2D1_DASH_STYLE dashStyle;
  FLOAT dashOffset;
} D2D1_STROKE_STYLE_PROPERTIES;

typedef void *HWND;

typedef struct {
  HWND hwnd;
  D2D1_SIZE_U pixelSize;
  D2D1_PRESENT_OPTIONS presentOptions;
} D2D1_HWND_RENDER_TARGET_PROPERTIES;

#endif
