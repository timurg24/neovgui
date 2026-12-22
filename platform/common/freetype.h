// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2017-2026 Alibek Omarov
// Copyright (C) 2026 Timur Gabdrakhmanov
// The original copyright holder was not involved in this port.

#pragma once

#include "platform/common/font.h"

#include <ft2build.h>
#include FT_FREETYPE_H  

#include <string>

namespace vgui 
{

    class FontPlat_FreeType : public BaseFontPlat
    {
    public:
        static FontPlat_FreeType* Create(const char* name, int tall, int wide, float rotation, int weight, bool italic, bool underline, bool strikeout, bool symbol, float scale);

        virtual ~FontPlat_FreeType() override;

        virtual bool equals( const char *newName, int newTall, int newWide, float newRotation, int newWeight, bool newItalic, bool newUnderline, bool newStrikeout, bool newSymbol, float newScale) override;
        virtual void getCharRGBA( int ch, int rgbaX, int rgbaY, int rgbaWide, int rgbaTall, unsigned char *rgba ) override;
        virtual void getCharABCwide( int ch, int &a, int &b, int &c ) override;
        virtual int getTall() override { return tall; }
        virtual int getWide() override { return wide; }
        virtual void drawSetTextFont( SurfacePlat * ) override { }
        virtual float getRasterScale() override { return scale; }
    private:
        FontPlat_FreeType();

        bool init(const char* newName, int newTall, int newWide, float newRotation, int newWeight, bool newItalic, bool newUnderline, bool newStrikeout, bool newSymbol, float newScale);
        void blendGlyphPixel(unsigned char* rgba, int rgbaWide, int rgbaTall, int x, int y, unsigned char coverage);

        std::string name;
        int tall, wide, weight;
        float rotation;
        bool italic, underline, strikeout, symbol;
        float scale = 0.0f;

        FT_Face face;
    };

} // namespace vgui