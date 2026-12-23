// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2017-2026 Alibek Omarov
// Copyright (C) 2026 Timur Gabdrakhmanov
// The original copyright holder was not involved in this port.


#include "support.h"
#include "font.h"

#include <string>
#include "surface.h"

// Public

vgui::RaylibSurface::RaylibSurface(Panel *embeddedPanel): SurfaceBase(embeddedPanel)
{

}

int vgui::RaylibSurface::createNewTextureID()
{
    textures.emplace_back();
    return static_cast<int>(textures.size() - 1);
}

/// @brief Gets the mouse position
/// @param x X position
/// @param y Y position 
void vgui::RaylibSurface::GetMousePos(int &x, int &y)
{
    Vector2 pos = GetMousePosition();
    x = static_cast<int>(pos.x / getGuiScale());
    y = static_cast<int>(pos.y / getGuiScale());
}

/// @brief Handles input
void vgui::RaylibSurface::handleInput()
{
    handleMouse();
    handleKeyboard();
}

// Protected

/// @brief Sets the draw color
/// @param r Red
/// @param g Green
/// @param b Blue
/// @param a Alpha
void vgui::RaylibSurface::drawSetColor(int r, int g, int b, int a)
{
    drawColor = {
        static_cast<unsigned char>(r),
        static_cast<unsigned char>(g),
        static_cast<unsigned char>(b),
        static_cast<unsigned char>(255 - a)
    };
}

/// @brief Draws a filled in rectangle, using the set color
/// @param x0 X position 0
/// @param y0 Y position 0
/// @param x1 X position 1
/// @param y1 Y position 1
void vgui::RaylibSurface::drawFilledRect(int x0, int y0, int x1, int y1)
{
    if(drawColor.a == 0) return;

    float left = (x0 + translate.x) * getGuiScale();
    float top = (y0 + translate.y) * getGuiScale();
    float right = (x1 + translate.x) * getGuiScale();
    float bottom = (y1 + translate.y) * getGuiScale();

    DrawRectangleRec({
        left, 
        top,
        right - left, 
        bottom - top
    }, drawColor);
}

/// @brief Draws a rectangle outline, using the set color
/// @param x0 X position 0
/// @param y0 Y position 0
/// @param x1 X position 1
/// @param y1 Y position 1
void vgui::RaylibSurface::drawOutlinedRect(int x0, int y0, int x1, int y1)
{
    if(drawColor.a >= 255) return;

    drawFilledRect( x0, y0, x1, y0 + 1 );
	drawFilledRect( x0, y1 - 1, x1, y1 );

	// inset vertically so the corners aren't drawn twice
	drawFilledRect( x0, y0 + 1, x0 + 1, y1 - 1 );
	drawFilledRect( x1 - 1, y0 + 1, x1, y1 - 1 );
}

/// @brief Sets the font for text drawing
/// @param font Font object
void vgui::RaylibSurface::drawSetTextFont(Font *font)
{
    currentFont = font;

    if(!font) return;

    int id = font->getId();

    if (fonts.find(id) != fonts.end())
        return;

    currentFont = font;

    int pixelHeight = font->getTall() * getGuiScale();

   ::Font rayFont{};
    rayFont.baseSize = pixelHeight;
    rayFont.glyphCount = 256;
    rayFont.glyphPadding = 2;

    rayFont.glyphs = static_cast<::GlyphInfo*>(
        MemAlloc(sizeof(::GlyphInfo) * rayFont.glyphCount)
    );

    if(!rayFont.glyphs) return;

    for(int ch = 0; ch < 256; ch++) {
        int a, b, c;
        font->getRasterCharABCWide(ch, a, b, c);

        int width = b;
        int height = pixelHeight;
        int horiAdvance = a + b + c;

        std::vector<unsigned char> pixels(width * height * 4);
        font->getCharRGBA(ch, 0, 0, width, height, pixels.data());

        unsigned char* grayscale = static_cast<unsigned char*>(MemAlloc(width * height));
        for(int i = 0; i < width * height; i++)
            grayscale[i] = pixels[i * 4 + 3];

        ::GlyphInfo glyph;
        glyph.value = ch;
        glyph.offsetX = a;
        glyph.offsetY = 0;
        glyph.advanceX = horiAdvance;

        ::Image img;
        img.data = grayscale;
        img.width = width;
        img.height = height;
        img.mipmaps = 1;
        img.format = PIXELFORMAT_UNCOMPRESSED_GRAYSCALE;

        glyph.image = img;

        rayFont.glyphs[ch] = glyph;
    }

    ::Image atlas = GenImageFontAtlas(
        rayFont.glyphs,
        &rayFont.recs,
        rayFont.glyphCount,
        rayFont.baseSize,
        rayFont.glyphPadding,
        1
    );

    rayFont.texture = LoadTextureFromImage(atlas);

    UnloadImage(atlas);

    fonts[id] = rayFont;
}

/// @brief Sets the text color
/// @param r Red
/// @param g Green
/// @param b Blue
/// @param a Alpha
void vgui::RaylibSurface::drawSetTextColor(int r, int g, int b, int a)
{
    textColor = {
        static_cast<unsigned char>(r),
        static_cast<unsigned char>(g),
        static_cast<unsigned char>(b),
        static_cast<unsigned char>(255 - a)
    };
}

/// @brief Sets the text position
/// @param x X position
/// @param y Y position
void vgui::RaylibSurface::drawSetTextPos(int x, int y)
{
    textPos = {(float)x,(float)y};
}

/// @brief Draws text
/// @param text Text
/// @param textLen Not used
void vgui::RaylibSurface::drawPrintText(const char *text, int textLen)
{
    if(!text || textLen <= 0) return;
    ::Vector2 position = {
        (textPos.x + translate.x) * getGuiScale(),
        (textPos.y + translate.y) * getGuiScale()
    };

    std::string str(text, textLen);

    DrawTextEx(
        fonts[currentFont->getId()],
        str.c_str(),
        position,
        currentFont->getTall() * getGuiScale(),
        0.0f,
        textColor
    );
}

/// @brief Uploads texture data to the GPU
/// @param id Texture ID
/// @param rgba Data
/// @param wide Width
/// @param tall Height
void vgui::RaylibSurface::drawSetTextureRGBA(int id, const char *rgba, int wide, int tall)
{
    if (id < 0 || static_cast<size_t>(id) >= textures.size())
        return;

    if (!rgba || wide <= 0 || tall <= 0)
        return;

    // who the FUCK decided to call it wide and tall
    // i hope they regret it as TI should regret designing TI-BASIC
    ::Image img{};
    img.data = const_cast<char*>(rgba);
    img.width = wide;
    img.height = tall;
    img.mipmaps = 1;
    img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

    ::Texture2D tex = LoadTextureFromImage(img);

    if(tex.id == 0) return;

    // unload before replacing
    if(textures[id].id != 0) UnloadTexture(textures[id]);

    textures[id] = tex;
}

/// @brief Sets the current texture
/// @param id Texture ID
void vgui::RaylibSurface::drawSetTexture(int id)
{
    currentID = -1;
    if(id < 0 || id >= static_cast<int>(textures.size())) return;
    if(textures[id].id == 0) return;
    currentID = id;
}

/// @brief Draws a textured rectangle, using the set texture
/// @param x0 X position 0
/// @param y0 Y position 0
/// @param x1 X position 1
/// @param y1 Y position 1
void vgui::RaylibSurface::drawTexturedRect(int x0, int y0, int x1, int y1)
{
    if(currentID == -1) return;
    float left = (x0 + translate.x) * getGuiScale();
    float top = (y0 + translate.y) * getGuiScale();
    float right = (x1 + translate.x) * getGuiScale();
    float bottom = (y1 + translate.y) * getGuiScale();

    ::Texture2D& tex = textures[currentID];

    DrawTexturePro(
        tex,
        {0.0f, 0.0f, (float)tex.width, (float)tex.height},
        {
            left, 
            top,
            right - left, 
            bottom - top
        },
        {0.0, 0.0}, // not centered
        0.0f,
        ::WHITE
    );
}

/// @brief Sets a new cursor
/// @param cursor New cursor
void vgui::RaylibSurface::setCursor(Cursor *newCursor)
{
    if(!newCursor || !IsWindowReady()) return;

    cursor = newCursor;

    Cursor::DefaultCursor state = cursor->getDefaultCursor();

    if(state != Cursor::DefaultCursor::DC_NONE) ShowCursor();

    switch(state)
    {
        case(Cursor::DefaultCursor::DC_USER): SetMouseCursor(MOUSE_CURSOR_DEFAULT); break;
        case(Cursor::DefaultCursor::DC_NONE): HideCursor(); break;
        case(Cursor::DefaultCursor::DC_ARROW): SetMouseCursor(MOUSE_CURSOR_ARROW); break;
        case(Cursor::DefaultCursor::DC_IBEAM): SetMouseCursor(MOUSE_CURSOR_IBEAM); break;
        case(Cursor::DefaultCursor::DC_HOURGLASS): SetMouseCursor(MOUSE_CURSOR_DEFAULT); break;
        case(Cursor::DefaultCursor::DC_CROSSHAIR): SetMouseCursor(MOUSE_CURSOR_CROSSHAIR); break;
        case(Cursor::DefaultCursor::DC_UP): SetMouseCursor(MOUSE_CURSOR_DEFAULT); break; // inop
        case(Cursor::DefaultCursor::DC_SIZENWSE): SetMouseCursor(MOUSE_CURSOR_RESIZE_NWSE); break;
        case(Cursor::DefaultCursor::DC_SIZENESW): SetMouseCursor(MOUSE_CURSOR_RESIZE_NESW); break;
        case(Cursor::DefaultCursor::DC_SIZEWE): SetMouseCursor(MOUSE_CURSOR_RESIZE_EW); break;
        case(Cursor::DefaultCursor::DC_SIZENS): SetMouseCursor(MOUSE_CURSOR_RESIZE_NS); break;
        case(Cursor::DefaultCursor::DC_SIZEALL): SetMouseCursor(MOUSE_CURSOR_RESIZE_ALL); break;
        case(Cursor::DefaultCursor::DC_NO): SetMouseCursor(MOUSE_CURSOR_NOT_ALLOWED ); break;
        case(Cursor::DefaultCursor::DC_HAND): SetMouseCursor(MOUSE_CURSOR_POINTING_HAND); break;
        case(Cursor::DefaultCursor::DC_LAST): SetMouseCursor(MOUSE_CURSOR_DEFAULT); break; // counter, inop
        default: SetMouseCursor(MOUSE_CURSOR_DEFAULT); break;
    }
}

/// @brief Set's the panels offset to the translate
/// @param panel Panel object
/// @param useInsets Whether to use the panel's insets
void vgui::RaylibSurface::pushMakeCurrent(Panel *panel, bool useInsets)
{
    if(paintStackPos >= VGUI_MAX_PAINT_STACK) {
        vgui_dprintf("vgui: paint state stack overflow, broken panel tree?\n");
        return;
    }

    int inset[4] = { 0, 0, 0, 0};
    int abs[4];    

    if(useInsets)
        panel->getInset( inset[0], inset[1], inset[2], inset[3] );

    panel->getAbsExtents(abs[0], abs[1], abs[2], abs[3]);

    PaintState *ps = &paintStack[paintStackPos++];

    ps->panel = panel;

    ps->translate[0] = abs[0] + inset[0];
	ps->translate[1] = abs[1] + inset[1];

    makeCurrent(ps);
}

/// @brief Pops the current panel (changing the offsets)
/// @param panel Panel
void vgui::RaylibSurface::popMakeCurrent(Panel *panel)
{
    if( paintStackPos <= 0 )
	{
		vgui_dprintf( "vgui: paint state stack underflow, broken panel tree?\n" );
		return;
	}

	if( paintStack[paintStackPos - 1].panel != panel )
	{
		vgui_dprintf( "vgui: paint state stack popped out of order, broken panel tree?\n" );
		return;
	}

	paintStackPos--;

	if( paintStackPos > 0 )
	{
		makeCurrent( &paintStack[paintStackPos - 1] );
	}
	else
	{
		// nothing draws outside a push/pop pair, but don't leave the last panel's state behind
		int abs[4];

		getPanel()->getAbsExtents( abs[0], abs[1], abs[2], abs[3] );

		translate.x = translate.y = 0;
	}
}

void vgui::RaylibSurface::makeCurrent(const PaintState *ps)
{
    translate.x = ps->translate[0];
    translate.y = ps->translate[1];
}


vgui::RaylibSurface::~RaylibSurface()
{
    for(auto& texture : textures) {
        if(texture.id != 0) UnloadTexture(texture);
    }
    textures.clear();

    for(auto& font : fonts) UnloadFont(font.second);
    fonts.clear();

    currentFont = nullptr;
}
