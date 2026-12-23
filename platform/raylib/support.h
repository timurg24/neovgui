// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2017-2026 Alibek Omarov
// Copyright (C) 2026 Timur Gabdrakhmanov
// The original copyright holder was not involved in this port.

#pragma once

#include "vgui.h"
#include "app.h"
#include "input.h"
#include "panel.h"
#include "surface.h"

#include <vector>
#include <unordered_map>
#include <memory>

#include <raylib.h>


/**
 * TODO:
 *  - Add a Scissor class to not draw out of bounds objects
 *  - Replace C-style pointers with RAII STL
 */

#define VGUI_MAX_PAINT_STACK 16

namespace vgui
{   
    class RaylibSurface;

    class RaylibApp : public App
    {
    public:
        RaylibApp() : App( true ) { }
        virtual void main(int, char**) override { }
    };  

    class RaylibSurface : public SurfaceBase 
    {
    public:
        RaylibSurface(Panel* embeddedPanel);
        ~RaylibSurface();

        // These virtual functions must be defined if you wish
        // to make this library for a standalone GUI application
        // I plan to implement them later to support this use case

        virtual void setTitle(const char*) override {}
        virtual bool setFullscreenMode( int, int, int ) { return false; }
        virtual void setWindowedMode() override {}
        virtual void setAsTopMost(bool) override {}
        virtual void createPopup(Panel *) override {}
        virtual bool hasFocus() override { return true; }
        virtual bool isWithin(int, int) override { return true; }
        virtual int createNewTextureID() override;
        virtual void GetMousePos(int &x, int &y) override;

        virtual void handleInput() override;
    protected:

        // This API is not optimal
        // This is what I get for trying to use a
        // 30 year old C++ library

        virtual void drawSetColor(int r, int g, int b, int a) override;
        virtual void drawFilledRect(int x0, int y0, int x1, int y1) override;
        virtual void drawOutlinedRect(int x0, int y0, int x1, int y1) override;
        virtual void drawSetTextFont(Font *font) override;
        virtual void drawSetTextColor(int r, int g, int b, int a) override;
        virtual void drawSetTextPos(int x, int y) override;
        virtual void drawPrintText(const char* text, int textLen) override;
        virtual void drawSetTextureRGBA(int id, const char *rgba, int wide, int tall) override;
        virtual void drawSetTexture(int id ) override;
        virtual void drawTexturedRect(int x0, int y0, int x1, int y1) override;
        virtual void invalidate(Panel*) override {}
        virtual void enableMouseCapture(bool) override {}
        virtual void setCursor(Cursor *newCursor) override;
        virtual void swapBuffers() override {}
        virtual void pushMakeCurrent(Panel* panel, bool useInsets) override;
        virtual void popMakeCurrent(Panel* panel) override;
        virtual void applyChanges() override {}

    private:
        ::Color drawColor = ::WHITE;
        ::Color textColor = ::WHITE;
        ::Vector2 textPos = { 0.0f, 0.0f };
        ::Vector2 translate = { 0.0f, 0.0f }; // local offset

        // Structure changes:
        // Textures displayed in vgui are now owned by the surface

        std::vector<::Texture2D> textures = {{}};
        int nextID = -1;
        int currentID = -1;

        std::unordered_map<int, ::Font> fonts;
        vgui::Font* currentFont = nullptr;

        struct PaintState
        {
            Panel *panel; // for validation only
            int translate[2];
            int clip[4];
        };

        PaintState paintStack[VGUI_MAX_PAINT_STACK];
        void makeCurrent(const PaintState* ps);
        int paintStackPos = 0;

        void handleMouse();
        void handleKeyboard();
    };

} // namespace vgui