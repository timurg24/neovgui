// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2017-2026 Alibek Omarov
// Copyright (C) 2026 Timur Gabdrakhmanov
// The original copyright holder was not involved in this port.

#include "freetype.h"

static FT_Library library = nullptr;

vgui::FontPlat_FreeType::FontPlat_FreeType() 
    : name(),
      tall(0),
      wide(0),
      weight(0),
      rotation(0.0f),
      italic(false),
      underline(false),
      strikeout(false),
      symbol(false),
      face(nullptr)
{

}

/// @brief Creates a new font instance
/// @return Pointer to font, or nullptr on failure
/// @note The caller owns the returned font and must delete it
vgui::FontPlat_FreeType *vgui::FontPlat_FreeType::Create(const char *name, int tall, int wide, float rotation, int weight, bool italic, bool underline, bool strikeout, bool symbol, float scale)
{
    auto* font = new FontPlat_FreeType();

    if(!font->init(
        name, tall, wide, rotation,
                    weight, italic, underline,
                    strikeout, symbol, scale)
    )
    {
        vgui_dprintf("vgui: FontPlat_FreeType init failed for \"%s\"\n", name);
        delete font;
        return nullptr;
    }

    return font;
}

/// @brief Checks if the requested configuration matches the current configuration
/// @return True if it matches
bool vgui::FontPlat_FreeType::equals(const char *newName, int newTall, int newWide, float newRotation, int newWeight, bool newItalic, bool newUnderline, bool newStrikeout, bool newSymbol, float newScale)
{
    return newName != nullptr &&
           name == newName &&
           tall == newTall &&
           wide == newWide &&
           rotation == newRotation &&
           weight == newWeight &&
           italic == newItalic &&
           underline == newUnderline &&
           strikeout == newStrikeout &&
           symbol == newSymbol &&
           scale == newScale;
}

/// @brief Rasterizes a character into an RGBA buffer
/// @param ch Character
/// @param rgbaX Horizontal destination offset
/// @param rgbaY Vertical destination offset
/// @param rgbaWide Destination buffer width
/// @param rgbaTall Destination buffer height
/// @param rgba Pointer to destination pixel data
void vgui::FontPlat_FreeType::getCharRGBA(int ch, int rgbaX, int rgbaY, int rgbaWide, int rgbaTall, unsigned char *rgba)
{

    if (!face || !rgba)
        return;

    // rasterizes into grayscale bitmap, accesable via face->glyph->bitmap
    if(FT_Load_Char(face, ch, FT_LOAD_RENDER))
        return;

    if(rgbaX < 0 || rgbaX >= rgbaWide) return;
    if(rgbaY < 0 || rgbaY >= rgbaTall) return;

    const FT_Bitmap& bitmap = face->glyph->bitmap;

    if (bitmap.pixel_mode != FT_PIXEL_MODE_GRAY) return;

    int ascender = face->size->metrics.ascender >> 6;
    int offsetY = ascender - face->glyph->bitmap_top;

    for(int y = 0; y < bitmap.rows; y++) {
        for(int x = 0; x < bitmap.width; x++) {
            unsigned char coverage = bitmap.buffer[y * bitmap.pitch + x];
            blendGlyphPixel(rgba, rgbaWide, rgbaTall,
                rgbaX + x, rgbaY + y + offsetY, coverage);
        }
    }
}

/// @brief Measures chracter spacing
/// @param ch Character
/// @param a Left bearing spacing
/// @param b Glyph width
/// @param c Right bearing spacing
void vgui::FontPlat_FreeType::getCharABCwide(int ch, int &a, int &b, int &c)
{
    a = b = c = 0;

    if(!face) return;

    if(FT_Load_Char(face, ch, FT_LOAD_RENDER)) return;

    FT_Glyph_Metrics& m = face->glyph->metrics;

    a = face->glyph->bitmap_left;
    b = face->glyph->bitmap.width;

    int advance = face->glyph->advance.x >> 6;

    c = advance - a - b;
}

bool vgui::FontPlat_FreeType::init(const char *newName, int newTall, int newWide, float newRotation, int newWeight, bool newItalic, bool newUnderline, bool newStrikeout, bool newSymbol, float newScale)
{
    if(!library)
    {
        if(FT_Init_FreeType(&library) != 0)
        return false;
    }

    if(FT_New_Face(library, newName, 0, &face) != 0)
        return false;
    
    if(FT_Set_Pixel_Sizes(face, newWide, newTall) != 0)
        return false;

    
    name = std::string(newName);
    tall = newTall;
    wide = newWide;
    rotation = newRotation;
    italic = newItalic;
    underline = newUnderline;
    strikeout = newStrikeout;
    symbol = newSymbol;
    weight = newWeight;
    scale = newScale;

    int pixelHeight = static_cast<int>(tall * scale);
    
    FT_Set_Pixel_Sizes(face, 0, pixelHeight);

    return true;
}

/// @brief Writes a single rasterized glyph pixel to RGBA buffer
/// @param rgba RGBA buffer
/// @param rgbaWide RGBA buffer width
/// @param rgbaTall RGBA buffer height
/// @param x X position
/// @param y Y position
/// @param coverage Pixel (alpha opacity)
void vgui::FontPlat_FreeType::blendGlyphPixel(unsigned char *rgba, int rgbaWide, int rgbaTall, int x, int y, unsigned char coverage)
{
    if( x < 0 || y < 0 || x >= rgbaWide || y >= rgbaTall )
		return;

    unsigned char *dst = &rgba[(y * rgbaWide + x) * 4];

    dst[0] = dst[1] = dst[2] = 255; // set to 255
    dst[3] = coverage;
}

vgui::FontPlat_FreeType::~FontPlat_FreeType()
{
    if(face)
        FT_Done_Face(face);
}