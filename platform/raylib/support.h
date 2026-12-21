// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2026 Timur Gabdrakhmanov

#pragma once

#include "vgui.h"
#include "app.h"
#include "input.h"
#include "panel.h"
#include "surface.h"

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

        virtual void setTitle(const char*) override {}
        virtual bool setFullscreenMode( int, int, int ) { return false; }
        virtual void setWindowedMode() override {}
        virtual void setAsTopMost( bool ) override {}
        virtual void createPopup( Panel * ) override {}
        virtual bool hasFocus() override { return true; }
        virtual bool isWithin( int, int ) override { return true; }
        virtual int createNewTextureID() override;
        virtual void GetMousePos( int &x, int &y ) override;
    };

} // namespace vgui