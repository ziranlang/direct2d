/* The WIC subset Direct2D bitmap render targets need; see d2d1.h. */
#ifndef ZIRAN_DIRECT2D_WINCODEC_H
#define ZIRAN_DIRECT2D_WINCODEC_H

#if defined(_WIN32) && !defined(ZIRAN_DIRECT2D_PORTABLE)
#include "system.h"
#else
#include "wic.h"
#endif

#endif
