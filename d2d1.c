#include "d2d1.h"
#include <ziran_value.h>
#include <zx.h>

static D2D1_MATRIX_3X2_F matrix(Value m) {
  D2D1_MATRIX_3X2_F out = {
      (FLOAT)zx_number(zx_get(m, "_11")), (FLOAT)zx_number(zx_get(m, "_12")),
      (FLOAT)zx_number(zx_get(m, "_21")), (FLOAT)zx_number(zx_get(m, "_22")),
      (FLOAT)zx_number(zx_get(m, "_31")), (FLOAT)zx_number(zx_get(m, "_32"))};
  return out;
}

static Value invertible(Value context, Value args) {
  (void)context;
  D2D1_MATRIX_3X2_F m = matrix(zx_get(args, 0));
  return zx_bool(D2D1IsMatrixInvertible(&m));
}

static void zx_module_init(void) {
  zxv_export("D2D1IsMatrixInvertible", zxv_bind(invertible, zx_null()));
}
