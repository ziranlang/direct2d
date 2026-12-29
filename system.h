/* System Direct2D, DirectWrite and WIC through the MinGW-w64 C bindings.
 * Their C macros declare aggregate returns by value, but the methods return
 * them through a hidden pointer; the wrappers below call them correctly. */
#ifndef ZIRAN_DIRECT2D_SYSTEM_H
#define ZIRAN_DIRECT2D_SYSTEM_H

#ifndef COBJMACROS
#define COBJMACROS
#endif
#include <initguid.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>

/* Some MinGW C macros omit optional COM arguments. */
#undef ID2D1RenderTarget_CreateBitmapBrush
#define ID2D1RenderTarget_CreateBitmapBrush(t, b, p, s, o)                             \
  (t)->lpVtbl->CreateBitmapBrush(t, b, p, s, o)
#undef ID2D1RenderTarget_CreateGradientStopCollection
#define ID2D1RenderTarget_CreateGradientStopCollection(t, s, n, g, e, o)               \
  (t)->lpVtbl->CreateGradientStopCollection(t, s, n, g, e, o)
#undef ID2D1LinearGradientBrush_GetStartPoint
#undef ID2D1LinearGradientBrush_GetEndPoint
#undef ID2D1Bitmap_GetSize
#undef ID2D1Bitmap_GetPixelSize
#undef ID2D1Bitmap_GetPixelFormat
#undef ID2D1SolidColorBrush_GetColor
#undef ID2D1RenderTarget_GetPixelFormat
#undef ID2D1RenderTarget_GetSize
#undef ID2D1RenderTarget_GetPixelSize

#define ZIRAN_D2D_AGGREGATE(T, R, Name)                                                \
  static inline R T##_##Name(T *object) {                                              \
    R value;                                                                           \
    ((R * (STDMETHODCALLTYPE *)(T *, R *))(void (*)(void))object->lpVtbl->Name)(       \
        object, &value);                                                               \
    return value;                                                                      \
  }
ZIRAN_D2D_AGGREGATE(ID2D1SolidColorBrush, D2D1_COLOR_F, GetColor)
ZIRAN_D2D_AGGREGATE(ID2D1RenderTarget, D2D1_PIXEL_FORMAT, GetPixelFormat)
ZIRAN_D2D_AGGREGATE(ID2D1RenderTarget, D2D1_SIZE_F, GetSize)
ZIRAN_D2D_AGGREGATE(ID2D1RenderTarget, D2D1_SIZE_U, GetPixelSize)
ZIRAN_D2D_AGGREGATE(ID2D1Bitmap, D2D1_PIXEL_FORMAT, GetPixelFormat)
ZIRAN_D2D_AGGREGATE(ID2D1Bitmap, D2D1_SIZE_F, GetSize)
ZIRAN_D2D_AGGREGATE(ID2D1Bitmap, D2D1_SIZE_U, GetPixelSize)
ZIRAN_D2D_AGGREGATE(ID2D1LinearGradientBrush, D2D1_POINT_2F, GetStartPoint)
ZIRAN_D2D_AGGREGATE(ID2D1LinearGradientBrush, D2D1_POINT_2F, GetEndPoint)
#undef ID2D1RadialGradientBrush_GetCenter
#undef ID2D1RadialGradientBrush_GetGradientOriginOffset
ZIRAN_D2D_AGGREGATE(ID2D1RadialGradientBrush, D2D1_POINT_2F, GetCenter)
ZIRAN_D2D_AGGREGATE(ID2D1RadialGradientBrush, D2D1_POINT_2F, GetGradientOriginOffset)
#undef ID2D1Layer_GetSize
ZIRAN_D2D_AGGREGATE(ID2D1Layer, D2D1_SIZE_F, GetSize)
#undef ZIRAN_D2D_AGGREGATE

#endif
