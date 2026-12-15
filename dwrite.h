/* DirectWrite 1.0 for Ziran; see d2d1.h for how the backend is chosen. */
#ifndef ZIRAN_DIRECT2D_DWRITE_H
#define ZIRAN_DIRECT2D_DWRITE_H

#if defined(_WIN32) && !defined(ZIRAN_DIRECT2D_PORTABLE)
#include "system.h"
#else
#include "dwrite_portable.h"
#endif

#endif
