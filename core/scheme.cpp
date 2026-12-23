// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2024-2026 Alibek Omarov

#include "scheme.h"
#include "vgui_internal.h"
#include "font.h"

using namespace vgui;

/// @brief Sets the schema to default parameters
/// @param guiScale GUI scale
Scheme::Scheme(float guiScale)
{
	setColor( SC_BLACK,      0,   0,   0,   0 );
	setColor( SC_WHITE,      255, 255, 255, 0 );
	setColor( SC_PRIMARY1,   102, 102, 153, 0 );
	setColor( SC_PRIMARY2,   153, 153, 204, 0 );
	setColor( SC_PRIMARY3,   204, 204, 255, 0 );
	setColor( SC_SECONDARY1, 102, 102, 102, 0 );
	setColor( SC_SECONDARY2, 153, 153, 153, 0 );
	setColor( SC_SECONDARY3, 204, 204, 204, 0 );
	setColor( SC_USER,       0,   0,   0, 0 );
	setFont(SF_PRIMARY1,
			new Font("Tuffy.ttf", 16, 0, 0, 400,
				false, false, false, false, guiScale));
	setFont(SF_PRIMARY2,
			new Font("Tuffy.ttf", 16, 0, 0, 400,
				false, false, false, false, guiScale));

	setFont(SF_PRIMARY3,
			new Font("Tuffy.ttf", 16, 0, 0, 400,
				false, false, false, false, guiScale));

	setFont(SF_SECONDARY,
			new Font("Tuffy.ttf", 16, 0, 0, 400,
				false, false, false, false, guiScale));

	for( int i = Cursor::DC_USER; i < Cursor::DC_LAST; i++ )
		setCursor( static_cast<SchemeCursor>( i ),
					  new Cursor( static_cast<Cursor::DefaultCursor>( i )));
}

/// @brief Sets the schema to values set in the schemaFile
/// @param guiScale GUI scale
/// @param schemaFile style.txt File
Scheme::Scheme(float guiScale, std::string schemaFile)
{
	setColor( SC_BLACK,      0,   0,   0,   0 );
	setColor( SC_WHITE,      255, 255, 255, 0 );
	setColor( SC_PRIMARY1,   102, 102, 153, 0 );
	setColor( SC_PRIMARY2,   153, 153, 204, 0 );
	setColor( SC_PRIMARY3,   204, 204, 255, 0 );
	setColor( SC_SECONDARY1, 102, 102, 102, 0 );
	setColor( SC_SECONDARY2, 153, 153, 153, 0 );
	setColor( SC_SECONDARY3, 204, 204, 204, 0 );
	setColor( SC_USER,       0,   0,   0, 0 );
	setFont(SF_PRIMARY1,
			new Font("Tuffy.ttf", 16, 0, 0, 400,
				false, false, false, false, guiScale));

	for( int i = Cursor::DC_USER; i < Cursor::DC_LAST; i++ )
		setCursor( static_cast<SchemeCursor>( i ),
					  new Cursor( static_cast<Cursor::DefaultCursor>( i )));
}

void Scheme::setColor(SchemeColor sc, int r, int g, int b, int a)
{
	colors[sc][0] = r;
	colors[sc][1] = g;
	colors[sc][2] = b;
	colors[sc][3] = a;
}

void Scheme::getColor(SchemeColor sc, int &r, int &g, int &b, int &a)
{
	r = colors[sc][0];
	g = colors[sc][1];
	b = colors[sc][2];
	a = colors[sc][3];
}

void Scheme::setFont(SchemeFont sf, Font *font)
{
	if( font )
		fonts[sf] = font;
}

Font *Scheme::getFont(SchemeFont sf)
{
	return fonts[sf];
}

void Scheme::setCursor(SchemeCursor scu, Cursor *cursor)
{
	if( cursor )
		cursors[scu] = cursor;
}

Cursor *Scheme::getCursor(SchemeCursor scu)
{
	return cursors[scu];
}
