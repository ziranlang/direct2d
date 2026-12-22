#include "dwrite.h"
#include <ziran_value.h>
#include <zx.h>

/* The default incremental tab stop of a text format, in DIPs. */
static Value tab_stop(Value context, Value args) {
  (void)context;
  IDWriteFactory *factory = NULL;
  IDWriteTextFormat *format = NULL;
  WCHAR family[] = {'s', 'a', 'n', 's', '-', 's', 'e', 'r', 'i', 'f', 0};
  WCHAR locale[] = {'e', 'n', '-', 'u', 's', 0};
  double result = 0;
  if (SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, &IID_IDWriteFactory,
                                    (IUnknown **)&factory)) &&
      SUCCEEDED(IDWriteFactory_CreateTextFormat(
          factory, family, NULL, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
          DWRITE_FONT_STRETCH_NORMAL, (FLOAT)zx_number(zx_get(args, 0)), locale,
          &format))) {
    result = IDWriteTextFormat_GetIncrementalTabStop(format);
  }
  if (format) {
    IDWriteTextFormat_Release(format);
  }
  if (factory) {
    IDWriteFactory_Release(factory);
  }
  return zx(result);
}

static void zx_module_init(void) {
  zxv_type_source(
      "export declare const DWriteIncrementalTabStop: (fontSize: number) => "
      "number;\n");
  zxv_export("DWriteIncrementalTabStop", zxv_bind(tab_stop, zx_null()));
}
