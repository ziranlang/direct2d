#define ID2D1Geometry_GetWidenedBounds(t, a, b, c, d, e)                               \
  (t)->lpVtbl->GetWidenedBounds(t, a, b, c, d, e)
#define ID2D1Geometry_CompareWithGeometry(t, a, b, c, d)                               \
  (t)->lpVtbl->CompareWithGeometry(t, a, b, c, d)
#define ID2D1Geometry_Simplify(t, a, b, c, d) (t)->lpVtbl->Simplify(t, a, b, c, d)
#define ID2D1Geometry_Tessellate(t, a, b, c) (t)->lpVtbl->Tessellate(t, a, b, c)
#define ID2D1Geometry_CombineWithGeometry(t, a, b, c, d, e)                            \
  (t)->lpVtbl->CombineWithGeometry(t, a, b, c, d, e)
#define ID2D1Geometry_Outline(t, a, b, c) (t)->lpVtbl->Outline(t, a, b, c)
#define ID2D1Geometry_ComputePointAtLength(t, a, b, c, d, e)                           \
  (t)->lpVtbl->ComputePointAtLength(t, a, b, c, d, e)
#define ID2D1Geometry_Widen(t, a, b, c, d, e) (t)->lpVtbl->Widen(t, a, b, c, d, e)
#define ID2D1Geometry_QueryInterface(t, a, b) (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1Geometry_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1Geometry_GetFactory(t, a) (t)->lpVtbl->GetFactory(t, a)
#define ID2D1TransformedGeometry_GetWidenedBounds(t, a, b, c, d, e)                    \
  (t)->lpVtbl->GetWidenedBounds(t, a, b, c, d, e)
#define ID2D1TransformedGeometry_CompareWithGeometry(t, a, b, c, d)                    \
  (t)->lpVtbl->CompareWithGeometry(t, a, b, c, d)
#define ID2D1TransformedGeometry_Simplify(t, a, b, c, d)                               \
  (t)->lpVtbl->Simplify(t, a, b, c, d)
#define ID2D1TransformedGeometry_Tessellate(t, a, b, c)                                \
  (t)->lpVtbl->Tessellate(t, a, b, c)
#define ID2D1TransformedGeometry_CombineWithGeometry(t, a, b, c, d, e)                 \
  (t)->lpVtbl->CombineWithGeometry(t, a, b, c, d, e)
#define ID2D1TransformedGeometry_Outline(t, a, b, c) (t)->lpVtbl->Outline(t, a, b, c)
#define ID2D1TransformedGeometry_ComputePointAtLength(t, a, b, c, d, e)                \
  (t)->lpVtbl->ComputePointAtLength(t, a, b, c, d, e)
#define ID2D1TransformedGeometry_Widen(t, a, b, c, d, e)                               \
  (t)->lpVtbl->Widen(t, a, b, c, d, e)

typedef struct ID2D1SimplifiedGeometrySinkVtbl {
  D2D_UNKNOWN_METHODS(ID2D1SimplifiedGeometrySink)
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

typedef struct ID2D1GeometrySinkVtbl {
  D2D_UNKNOWN_METHODS(ID2D1GeometrySink)
  void (*SetFillMode)(ID2D1GeometrySink *, D2D1_FILL_MODE);
  void (*SetSegmentFlags)(ID2D1GeometrySink *, D2D1_PATH_SEGMENT);
  void (*BeginFigure)(ID2D1GeometrySink *, D2D1_POINT_2F, D2D1_FIGURE_BEGIN);
  void (*AddLines)(ID2D1GeometrySink *, const D2D1_POINT_2F *, UINT32);
  void (*AddBeziers)(ID2D1GeometrySink *, const D2D1_BEZIER_SEGMENT *, UINT32);
  void (*EndFigure)(ID2D1GeometrySink *, D2D1_FIGURE_END);
  HRESULT (*Close)(ID2D1GeometrySink *);
  void (*AddLine)(ID2D1GeometrySink *, D2D1_POINT_2F);
  void (*AddBezier)(ID2D1GeometrySink *, const D2D1_BEZIER_SEGMENT *);
  void (*AddQuadraticBezier)(ID2D1GeometrySink *,
                             const D2D1_QUADRATIC_BEZIER_SEGMENT *);
  void (*AddQuadraticBeziers)(ID2D1GeometrySink *,
                              const D2D1_QUADRATIC_BEZIER_SEGMENT *, UINT32);
  void (*AddArc)(ID2D1GeometrySink *, const D2D1_ARC_SEGMENT *);
} ID2D1GeometrySinkVtbl;

#define ID2D1GeometrySink_QueryInterface(t, a, b) (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1GeometrySink_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1GeometrySink_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1GeometrySink_SetFillMode(t, a) (t)->lpVtbl->SetFillMode(t, a)
#define ID2D1GeometrySink_SetSegmentFlags(t, a) (t)->lpVtbl->SetSegmentFlags(t, a)
#define ID2D1GeometrySink_BeginFigure(t, a, b) (t)->lpVtbl->BeginFigure(t, a, b)
#define ID2D1GeometrySink_AddLines(t, a, b) (t)->lpVtbl->AddLines(t, a, b)
#define ID2D1GeometrySink_AddBeziers(t, a, b) (t)->lpVtbl->AddBeziers(t, a, b)
#define ID2D1GeometrySink_EndFigure(t, a) (t)->lpVtbl->EndFigure(t, a)
#define ID2D1GeometrySink_Close(t) (t)->lpVtbl->Close(t)
#define ID2D1GeometrySink_AddLine(t, a) (t)->lpVtbl->AddLine(t, a)
#define ID2D1GeometrySink_AddBezier(t, a) (t)->lpVtbl->AddBezier(t, a)
#define ID2D1GeometrySink_AddQuadraticBezier(t, a) (t)->lpVtbl->AddQuadraticBezier(t, a)
#define ID2D1GeometrySink_AddQuadraticBeziers(t, a, b)                                 \
  (t)->lpVtbl->AddQuadraticBeziers(t, a, b)
#define ID2D1GeometrySink_AddArc(t, a) (t)->lpVtbl->AddArc(t, a)

typedef struct ID2D1PathGeometryVtbl {
  D2D_GEOMETRY_METHODS(ID2D1PathGeometry)
  HRESULT (*Open)(ID2D1PathGeometry *, ID2D1GeometrySink **);
  HRESULT (*Stream)(ID2D1PathGeometry *, ID2D1GeometrySink *);
  HRESULT (*GetSegmentCount)(ID2D1PathGeometry *, UINT32 *);
  HRESULT (*GetFigureCount)(ID2D1PathGeometry *, UINT32 *);
} ID2D1PathGeometryVtbl;

#define ID2D1PathGeometry_QueryInterface(t, a, b) (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1PathGeometry_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1PathGeometry_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1PathGeometry_GetFactory(t, a) (t)->lpVtbl->GetFactory(t, a)
#define ID2D1PathGeometry_GetBounds(t, a, b) (t)->lpVtbl->GetBounds(t, a, b)
#define ID2D1PathGeometry_ComputeLength(t, a, b, c)                                    \
  (t)->lpVtbl->ComputeLength(t, a, b, c)
#define ID2D1PathGeometry_ComputeArea(t, a, b, c) (t)->lpVtbl->ComputeArea(t, a, b, c)
#define ID2D1PathGeometry_FillContainsPoint(t, a, b, c, d)                             \
  (t)->lpVtbl->FillContainsPoint(t, a, b, c, d)
#define ID2D1PathGeometry_StrokeContainsPoint(t, a, b, c, d, e, f)                     \
  (t)->lpVtbl->StrokeContainsPoint(t, a, b, c, d, e, f)
#define ID2D1PathGeometry_GetWidenedBounds(t, a, b, c, d, e)                           \
  (t)->lpVtbl->GetWidenedBounds(t, a, b, c, d, e)
#define ID2D1PathGeometry_CompareWithGeometry(t, a, b, c, d)                           \
  (t)->lpVtbl->CompareWithGeometry(t, a, b, c, d)
#define ID2D1PathGeometry_Simplify(t, a, b, c, d) (t)->lpVtbl->Simplify(t, a, b, c, d)
#define ID2D1PathGeometry_Tessellate(t, a, b, c) (t)->lpVtbl->Tessellate(t, a, b, c)
#define ID2D1PathGeometry_CombineWithGeometry(t, a, b, c, d, e)                        \
  (t)->lpVtbl->CombineWithGeometry(t, a, b, c, d, e)
#define ID2D1PathGeometry_Outline(t, a, b, c) (t)->lpVtbl->Outline(t, a, b, c)
#define ID2D1PathGeometry_ComputePointAtLength(t, a, b, c, d, e)                       \
  (t)->lpVtbl->ComputePointAtLength(t, a, b, c, d, e)
#define ID2D1PathGeometry_Widen(t, a, b, c, d, e) (t)->lpVtbl->Widen(t, a, b, c, d, e)
#define ID2D1PathGeometry_Open(t, a) (t)->lpVtbl->Open(t, a)
#define ID2D1PathGeometry_Stream(t, a) (t)->lpVtbl->Stream(t, a)
#define ID2D1PathGeometry_GetSegmentCount(t, a) (t)->lpVtbl->GetSegmentCount(t, a)
#define ID2D1PathGeometry_GetFigureCount(t, a) (t)->lpVtbl->GetFigureCount(t, a)

typedef struct ID2D1GeometryGroupVtbl {
  D2D_GEOMETRY_METHODS(ID2D1GeometryGroup)
  D2D1_FILL_MODE (*GetFillMode)(ID2D1GeometryGroup *);
  UINT32 (*GetSourceGeometryCount)(ID2D1GeometryGroup *);
  void (*GetSourceGeometries)(ID2D1GeometryGroup *, ID2D1Geometry **, UINT32);
} ID2D1GeometryGroupVtbl;

#define ID2D1GeometryGroup_QueryInterface(t, a, b) (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1GeometryGroup_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1GeometryGroup_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1GeometryGroup_GetFactory(t, a) (t)->lpVtbl->GetFactory(t, a)
#define ID2D1GeometryGroup_GetBounds(t, a, b) (t)->lpVtbl->GetBounds(t, a, b)
#define ID2D1GeometryGroup_ComputeLength(t, a, b, c)                                   \
  (t)->lpVtbl->ComputeLength(t, a, b, c)
#define ID2D1GeometryGroup_ComputeArea(t, a, b, c) (t)->lpVtbl->ComputeArea(t, a, b, c)
#define ID2D1GeometryGroup_FillContainsPoint(t, a, b, c, d)                            \
  (t)->lpVtbl->FillContainsPoint(t, a, b, c, d)
#define ID2D1GeometryGroup_StrokeContainsPoint(t, a, b, c, d, e, f)                    \
  (t)->lpVtbl->StrokeContainsPoint(t, a, b, c, d, e, f)
#define ID2D1GeometryGroup_GetWidenedBounds(t, a, b, c, d, e)                          \
  (t)->lpVtbl->GetWidenedBounds(t, a, b, c, d, e)
#define ID2D1GeometryGroup_CompareWithGeometry(t, a, b, c, d)                          \
  (t)->lpVtbl->CompareWithGeometry(t, a, b, c, d)
#define ID2D1GeometryGroup_Simplify(t, a, b, c, d) (t)->lpVtbl->Simplify(t, a, b, c, d)
#define ID2D1GeometryGroup_Tessellate(t, a, b, c) (t)->lpVtbl->Tessellate(t, a, b, c)
#define ID2D1GeometryGroup_CombineWithGeometry(t, a, b, c, d, e)                       \
  (t)->lpVtbl->CombineWithGeometry(t, a, b, c, d, e)
#define ID2D1GeometryGroup_Outline(t, a, b, c) (t)->lpVtbl->Outline(t, a, b, c)
#define ID2D1GeometryGroup_ComputePointAtLength(t, a, b, c, d, e)                      \
  (t)->lpVtbl->ComputePointAtLength(t, a, b, c, d, e)
#define ID2D1GeometryGroup_Widen(t, a, b, c, d, e) (t)->lpVtbl->Widen(t, a, b, c, d, e)
#define ID2D1GeometryGroup_GetFillMode(t) (t)->lpVtbl->GetFillMode(t)
#define ID2D1GeometryGroup_GetSourceGeometryCount(t)                                   \
  (t)->lpVtbl->GetSourceGeometryCount(t)
#define ID2D1GeometryGroup_GetSourceGeometries(t, a, b)                                \
  (t)->lpVtbl->GetSourceGeometries(t, a, b)

typedef struct ID2D1MeshVtbl {
  D2D_RESOURCE_METHODS(ID2D1Mesh)
  HRESULT (*Open)(ID2D1Mesh *, ID2D1TessellationSink **);
} ID2D1MeshVtbl;

#define ID2D1Mesh_QueryInterface(t, a, b) (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1Mesh_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1Mesh_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1Mesh_GetFactory(t, a) (t)->lpVtbl->GetFactory(t, a)
#define ID2D1Mesh_Open(t, a) (t)->lpVtbl->Open(t, a)

typedef struct ID2D1TessellationSinkVtbl {
  D2D_UNKNOWN_METHODS(ID2D1TessellationSink)
  void (*AddTriangles)(ID2D1TessellationSink *, const D2D1_TRIANGLE *, UINT32);
  HRESULT (*Close)(ID2D1TessellationSink *);
} ID2D1TessellationSinkVtbl;

#define ID2D1TessellationSink_QueryInterface(t, a, b)                                  \
  (t)->lpVtbl->QueryInterface(t, a, b)
#define ID2D1TessellationSink_AddRef(t) (t)->lpVtbl->AddRef(t)
#define ID2D1TessellationSink_Release(t) (t)->lpVtbl->Release(t)
#define ID2D1TessellationSink_AddTriangles(t, a, b) (t)->lpVtbl->AddTriangles(t, a, b)
#define ID2D1TessellationSink_Close(t) (t)->lpVtbl->Close(t)
#define ID2D1Factory_CreatePathGeometry(t, a) (t)->lpVtbl->CreatePathGeometry(t, a)
#define ID2D1Factory_CreateGeometryGroup(t, a, b, c, d)                                \
  (t)->lpVtbl->CreateGeometryGroup(t, a, b, c, d)
#define ID2D1RenderTarget_CreateMesh(t, a) (t)->lpVtbl->CreateMesh(t, a)
#define ID2D1RenderTarget_FillMesh(t, a, b) (t)->lpVtbl->FillMesh(t, a, b)
