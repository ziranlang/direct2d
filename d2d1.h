/* Direct2D 1.0 for Ziran. On Windows a native C compiler uses the system
 * Direct2D (include this file by path; keep this directory off the include
 * path there). Elsewhere, and in Ziran's C frontend, the portable C99
 * implementation renders into WIC memory bitmaps. */
#ifndef ZIRAN_DIRECT2D_D2D1_H
#define ZIRAN_DIRECT2D_D2D1_H

#if defined(_WIN32) && !defined(ZIRAN_DIRECT2D_PORTABLE)
#include "system.h"
#else
#include "d2d1_portable.h"
#endif

#endif
