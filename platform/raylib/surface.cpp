// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2026 Timur Gabdrakhmanov

#include "support.h"

#include <raylib.h>

int vgui::RaylibSurface::createNewTextureID()
{
    return 0;
}

/// @brief Gets the mouse position
/// @param x X position
/// @param y Y position 
void vgui::RaylibSurface::GetMousePos(int &x, int &y)
{
    Vector2 pos = GetMousePosition();
    x = pos.x;
    y = pos.y;
}
