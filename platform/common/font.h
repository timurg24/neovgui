// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2024-2026 Alibek Omarov

#ifndef PLATFORM_COMMON_FONT_H
#define PLATFORM_COMMON_FONT_H
#include "fileimage.h"

namespace vgui
{
class SurfacePlat;

class BaseFontPlat
{
public:
	virtual ~BaseFontPlat() {}
	virtual bool equals( const char *, int, int, float, int, bool, bool, bool, bool, float) = 0;
	virtual void getCharRGBA( int, int, int, int, int, unsigned char * ) = 0;
	virtual void getCharABCwide( int ch , int &a, int &b, int &c ) = 0;
	virtual int getTall() = 0;
	virtual int getWide() = 0;
	virtual void drawSetTextFont( SurfacePlat* ) = 0;
	virtual float getRasterScale() { return 1.0f; }
};

// platform-specific font implementation
BaseFontPlat *FontPlat_CreateSystem( const char *name, int tall, int wide, float rotation, int weight, bool italic, bool underline, bool strikeout, bool symbol, float scale);

}
#endif // PLATFORM_COMMON_FONT_H
