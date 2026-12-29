/* DirectWrite callback interfaces. The application supplies the renderer. */
#ifndef ZIRAN_DWRITE_TEXT_RENDERER_H
#define ZIRAN_DWRITE_TEXT_RENDERER_H
#define DW_SNAP_VTABLE(T)                                                              \
  HRESULT (*QueryInterface)(T *, REFIID, void **);                                     \
  ULONG (*AddRef)(T *);                                                                \
  ULONG (*Release)(T *);                                                               \
  HRESULT (*IsPixelSnappingDisabled)(T *, void *, BOOL *);                             \
  HRESULT (*GetCurrentTransform)(T *, void *, DWRITE_MATRIX *);                        \
  HRESULT (*GetPixelsPerDip)(T *, void *, FLOAT *)

typedef struct IDWritePixelSnappingVtbl {
  DW_SNAP_VTABLE(IDWritePixelSnapping);
} IDWritePixelSnappingVtbl;

typedef struct IDWriteTextRendererVtbl {
  DW_SNAP_VTABLE(IDWriteTextRenderer);
  HRESULT (*DrawGlyphRun)(IDWriteTextRenderer *, void *, FLOAT, FLOAT,
                          DWRITE_MEASURING_MODE, const DWRITE_GLYPH_RUN *,
                          const DWRITE_GLYPH_RUN_DESCRIPTION *, IUnknown *);
  HRESULT (*DrawUnderline)(IDWriteTextRenderer *, void *, FLOAT, FLOAT,
                           const DWRITE_UNDERLINE *, IUnknown *);
  HRESULT (*DrawStrikethrough)(IDWriteTextRenderer *, void *, FLOAT, FLOAT,
                               const DWRITE_STRIKETHROUGH *, IUnknown *);
  HRESULT (*DrawInlineObject)(IDWriteTextRenderer *, void *, FLOAT, FLOAT,
                              IDWriteInlineObject *, BOOL, BOOL, IUnknown *);
} IDWriteTextRendererVtbl;

#undef DW_SNAP_VTABLE

typedef struct IDWriteInlineObjectVtbl {
  HRESULT (*QueryInterface)(IDWriteInlineObject *, REFIID, void **);
  ULONG (*AddRef)(IDWriteInlineObject *);
  ULONG (*Release)(IDWriteInlineObject *);
  HRESULT (*Draw)(IDWriteInlineObject *, void *, IDWriteTextRenderer *, FLOAT, FLOAT,
                  BOOL, BOOL, IUnknown *);
  HRESULT (*GetMetrics)(IDWriteInlineObject *, DWRITE_INLINE_OBJECT_METRICS *);
  HRESULT (*GetOverhangMetrics)(IDWriteInlineObject *, DWRITE_OVERHANG_METRICS *);
  HRESULT (*GetBreakConditions)(IDWriteInlineObject *, DWRITE_BREAK_CONDITION *,
                                DWRITE_BREAK_CONDITION *);
} IDWriteInlineObjectVtbl;

#define IDWritePixelSnapping_QueryInterface(t, a, b)                                   \
  (t)->lpVtbl->QueryInterface(t, a, b)
#define IDWritePixelSnapping_AddRef(t) (t)->lpVtbl->AddRef(t)
#define IDWritePixelSnapping_Release(t) (t)->lpVtbl->Release(t)
#define IDWritePixelSnapping_IsPixelSnappingDisabled(t, a, b)                          \
  (t)->lpVtbl->IsPixelSnappingDisabled(t, a, b)
#define IDWritePixelSnapping_GetCurrentTransform(t, a, b)                              \
  (t)->lpVtbl->GetCurrentTransform(t, a, b)
#define IDWritePixelSnapping_GetPixelsPerDip(t, a, b)                                  \
  (t)->lpVtbl->GetPixelsPerDip(t, a, b)
#define IDWriteTextRenderer_QueryInterface(t, a, b) (t)->lpVtbl->QueryInterface(t, a, b)
#define IDWriteTextRenderer_AddRef(t) (t)->lpVtbl->AddRef(t)
#define IDWriteTextRenderer_Release(t) (t)->lpVtbl->Release(t)
#define IDWriteTextRenderer_IsPixelSnappingDisabled(t, a, b)                           \
  (t)->lpVtbl->IsPixelSnappingDisabled(t, a, b)
#define IDWriteTextRenderer_GetCurrentTransform(t, a, b)                               \
  (t)->lpVtbl->GetCurrentTransform(t, a, b)
#define IDWriteTextRenderer_GetPixelsPerDip(t, a, b)                                   \
  (t)->lpVtbl->GetPixelsPerDip(t, a, b)
#define IDWriteTextRenderer_DrawGlyphRun(t, a, b, c, d, e, f, g)                       \
  (t)->lpVtbl->DrawGlyphRun(t, a, b, c, d, e, f, g)
#define IDWriteTextRenderer_DrawUnderline(t, a, b, c, d, e)                            \
  (t)->lpVtbl->DrawUnderline(t, a, b, c, d, e)
#define IDWriteTextRenderer_DrawStrikethrough(t, a, b, c, d, e)                        \
  (t)->lpVtbl->DrawStrikethrough(t, a, b, c, d, e)
#define IDWriteTextRenderer_DrawInlineObject(t, a, b, c, d, e, f, g)                   \
  (t)->lpVtbl->DrawInlineObject(t, a, b, c, d, e, f, g)
#define IDWriteInlineObject_QueryInterface(t, a, b) (t)->lpVtbl->QueryInterface(t, a, b)
#define IDWriteInlineObject_AddRef(t) (t)->lpVtbl->AddRef(t)
#define IDWriteInlineObject_Release(t) (t)->lpVtbl->Release(t)
#define IDWriteInlineObject_Draw(t, a, b, c, d, e, f, g)                               \
  (t)->lpVtbl->Draw(t, a, b, c, d, e, f, g)
#define IDWriteInlineObject_GetMetrics(t, a) (t)->lpVtbl->GetMetrics(t, a)
#define IDWriteInlineObject_GetOverhangMetrics(t, a)                                   \
  (t)->lpVtbl->GetOverhangMetrics(t, a)
#define IDWriteInlineObject_GetBreakConditions(t, a, b)                                \
  (t)->lpVtbl->GetBreakConditions(t, a, b)
#endif
