// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2017-2026 Alibek Omarov
// Copyright (C) 2026 Timur Gabdrakhmanov
// The original copyright holder was not involved in this port.


#include "support.h"

void vgui::RaylibSurface::handleMouse()
{
    ::Vector2 mouse = GetMousePosition();

    App* application = getApp();

    // mouse movement

    application->internalCursorMoved(
        static_cast<int>(mouse.x / getGuiScale()),
        static_cast<int>(mouse.y / getGuiScale()),
        this
    );

    int mouseKey = -1;
    

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        application->internalMousePressed(
            vgui::MOUSE_LEFT, this
        );
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
    {
        application->internalMouseReleased(
            vgui::MOUSE_LEFT, this
        );
    }
}

void vgui::RaylibSurface::handleKeyboard()
{
    App* application = getApp();

    int key = GetKeyPressed();
    if(key>0) {

    }
}