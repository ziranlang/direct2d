/* Shared by Direct2D paths and DirectWrite font outlines. */
#ifndef ZIRAN_GEOMETRY_SINK_H
#define ZIRAN_GEOMETRY_SINK_H

typedef struct {
  FLOAT x, y;
} D2D1_POINT_2F;

typedef struct ID2D1SimplifiedGeometrySink ID2D1SimplifiedGeometrySink;

struct ID2D1SimplifiedGeometrySink {
  const struct ID2D1SimplifiedGeometrySinkVtbl *lpVtbl;
};

static const IID IID_ID2D1SimplifiedGeometrySink = {
    0x2cd9069e, 0x12e2, 0x11dc, {0x9f, 0xed, 0x0, 0x11, 0x43, 0xa0, 0x55, 0xf9}};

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
  D2D1_PATH_SEGMENT_NONE = 0x00000000,
  D2D1_PATH_SEGMENT_FORCE_UNSTROKED = 0x00000001,
  D2D1_PATH_SEGMENT_FORCE_ROUND_LINE_JOIN = 0x00000002
} D2D1_PATH_SEGMENT;

#define D2D1_PATH_SEGMENT_FORCE_DWORD 0xffffffffu

typedef struct {
  D2D1_POINT_2F point1, point2, point3;
} D2D1_BEZIER_SEGMENT;

typedef struct ID2D1SimplifiedGeometrySinkVtbl {
  DW_UNKNOWN(ID2D1SimplifiedGeometrySink)
  void (*SetFillMode)(ID2D1SimplifiedGeometrySink *, D2D1_FILL_MODE);
  void (*SetSegmentFlags)(ID2D1SimplifiedGeometrySink *, D2D1_PATH_SEGMENT);
  void (*BeginFigure)(ID2D1SimplifiedGeometrySink *, D2D1_POINT_2F, D2D1_FIGURE_BEGIN);
  void (*AddLines)(ID2D1SimplifiedGeometrySink *, const D2D1_POINT_2F *, UINT32);
  void (*AddBeziers)(ID2D1SimplifiedGeometrySink *, const D2D1_BEZIER_SEGMENT *,
                     UINT32);
  void (*EndFigure)(ID2D1SimplifiedGeometrySink *, D2D1_FIGURE_END);
  HRESULT (*Close)(ID2D1SimplifiedGeometrySink *);
} ID2D1SimplifiedGeometrySinkVtbl;

#define ID2D1SimplifiedGeometrySink_QueryInterface(t, a, b)                            \
  (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1SimplifiedGeometrySink_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1SimplifiedGeometrySink_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1SimplifiedGeometrySink_SetFillMode(t, a) (t)->lpVtbl->SetFillMode(t, a)
#define ID2D1SimplifiedGeometrySink_SetSegmentFlags(t, a)                              \
  (t)->lpVtbl->SetSegmentFlags(t, a)
#define ID2D1SimplifiedGeometrySink_BeginFigure(t, a, b)                               \
  (t)->lpVtbl->BeginFigure(t, a, b)
#define ID2D1SimplifiedGeometrySink_AddLines(t, a, b) (t)->lpVtbl->AddLines(t, a, b)
#define ID2D1SimplifiedGeometrySink_AddBeziers(t, a, b) (t)->lpVtbl->AddBeziers(t, a, b)
#define ID2D1SimplifiedGeometrySink_EndFigure(t, a) (t)->lpVtbl->EndFigure(t, a)
#define ID2D1SimplifiedGeometrySink_Close(t) (t)->lpVtbl->Close(t)

typedef ID2D1SimplifiedGeometrySink IDWriteGeometrySink;
#endif
