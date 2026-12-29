# Direct2D for Ziran

C99 implementations of a subset of the
[Direct2D 1.0](https://learn.microsoft.com/windows/win32/direct2d/direct2d-portal) and
[DirectWrite 1.0](https://learn.microsoft.com/windows/win32/directwrite/direct-write-portal)
C interfaces. Include `<d2d1.h>`, `<dwrite.h>` and `<wincodec.h>` from a Ziran C
program, or add this directory to a C99 compiler's include path and link the math
library.

```c
#include <d2d1.h>
#include <stdio.h>

int main(void) {
  ID2D1Factory *factory = NULL;
  IWICImagingFactory *wic = NULL;
  IWICBitmap *bitmap = NULL;
  ID2D1RenderTarget *target = NULL;
  ID2D1SolidColorBrush *brush = NULL;
  D2D1_RENDER_TARGET_PROPERTIES properties = {0};
  D2D1_COLOR_F white = {1, 1, 1, 1}, blue = {0, 0, 1, 1};
  D2D1_ROUNDED_RECT button = {{4, 4, 60, 28}, 6, 6};
  BYTE pixel[4];
  WICRect probe = {32, 16, 1, 1};
  CoInitializeEx(NULL, COINIT_MULTITHREADED);
  D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &IID_ID2D1Factory, NULL,
                    (void **)&factory);
  CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER,
                   &IID_IWICImagingFactory, (void **)&wic);
  IWICImagingFactory_CreateBitmap(wic, 64, 32, &GUID_WICPixelFormat32bppPBGRA,
                                  WICBitmapCacheOnLoad, &bitmap);
  ID2D1Factory_CreateWicBitmapRenderTarget(factory, bitmap, &properties, &target);
  ID2D1RenderTarget_CreateSolidColorBrush(target, &blue, NULL, &brush);
  ID2D1RenderTarget_BeginDraw(target);
  ID2D1RenderTarget_Clear(target, &white);
  ID2D1RenderTarget_FillRoundedRectangle(target, &button, (ID2D1Brush *)brush);
  ID2D1RenderTarget_EndDraw(target, NULL, NULL);
  IWICBitmap_CopyPixels(bitmap, &probe, 4, 4, pixel);
  printf("%d %d %d\n", pixel[2], pixel[1], pixel[0]); /* 0 0 255 */
  return 0;
}
```

The portable backend draws into WIC memory bitmaps in 32bpp premultiplied BGRA
with antialiased coverage: solid color brushes, rectangles, rounded rectangles,
ellipses, lines, rectangle, rounded rectangle and ellipse geometries, transforms,
axis-aligned clips, DPI and drawing state blocks. Transformed geometries retain
their immediate source and compose nested matrices before applying stroke
width. The target transform then acts on both the geometry and its stroke. Bitmap resources accept
premultiplied BGRA8 rows or WIC sources, support rectangular updates and
bitmap copies, and draw with nearest or linear sampling and opacity. The bitmap
path tests destination pixel centers and uses the target transform and clip.
Compatible targets expose a live bitmap. Shared ID2D1Bitmap views retain the
same pixel storage. Bitmap and gradient brushes, graphics opacity masks and
nested layers support offscreen composition. Each active layer uses a full-size
intermediate surface and an additional surface for optional masks. ClearType
layer initialization and text opacity masks are unsupported.
Path sinks, groups and meshes use the same polygon rasterizer. Widening a
primitive uses its closed contours. A general path still uses separate edge
strokes. Stroke resources retain caps, joins and dash patterns. Drawing with
custom dashes and joins is incomplete.

DirectWrite supports local TrueType files, custom collections, family matching,
range formatting, hit testing, text renderer callbacks and glyph masks.
The implementation shares `ziran/raster` for TrueType parsing, metrics, curve
flattening and mask coverage. The text analyzer handles simple cmap runs and
plain bidirectional paragraphs. Complex shaping, full Unicode line breaking,
sideways glyphs, TTC collections and automatic OS font discovery remain unsupported.
The portable system collection contains the TrueType resources registered by
`AddFontResourceW` in this image. `RemoveFontResourceW` updates new snapshots.
`CreateFontFromLOGFONT` resolves a registered family, weight and style. Memory
DCs keep a selected physical face until deselection. The owning bitmap render
target must outlive a binding to its DC.

For portable window targets the host passes a `D2dWindow` as `HWND` and keeps
it alive through target release. The state callback reports occlusion and the
present callback receives the BGRA frame, stride and presentation options on
successful `EndDraw`. `Resize` replaces the pixel buffer while retaining DPI.
`d2d_create_surface` allocates a reference-counted BGRA8 surface with an
explicit byte stride. The DXGI target writes into that shared storage directly.
These host interfaces do not import OS handles or GPU textures. Windows builds
using the system libraries take native HWND and DXGI objects.

The [coverage suite](https://ziran-lang.org/coverage/direct2d) checks individual
operations and declarations. A declaration comparison checks the C interface
and does not imply full implementation or Windows binary compatibility.

On Windows, a native C compiler uses the system Direct2D, DirectWrite and WIC
instead: include `d2d1.h` from this directory by path and keep the directory off
the include path, or define `ZIRAN_DIRECT2D_PORTABLE` to use the portable
backend there too. `system.h` corrects the MinGW-w64 C macros for methods that
return structures (`GetSize`, `GetPixelSize`, `GetPixelFormat`, `GetColor`); the
system methods return those through a hidden pointer. Link `d2d1`, `dwrite`,
`windowscodecs`, `ole32` and `uuid`.

The `d2d1` and `dwrite` entries expose `D2D1IsMatrixInvertible` and
`DWriteIncrementalTabStop` to TypeScript. Declarations follow Microsoft's
documentation; no Windows SDK, MinGW-w64 or Wine source is included.
