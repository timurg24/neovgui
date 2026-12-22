// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2024-2026 Alibek Omarov

#include "platform/common/font.h"
#include "vgui_internal.h"
#include "platform/common/freetype.h"

using namespace vgui;

// the sheet is a single row of cells, one per byte value
static constexpr int FONT_SHEET_CELLS = 256;

vgui::BaseFontPlat *vgui::FontPlat_CreateSystem(
    const char *name,
    int tall,
    int wide,
    float rotation,
    int weight,
    bool italic,
    bool underline,
    bool strikeout,
    bool symbol,
    float scale
)
{
    return FontPlat_FreeType::Create(
        name, tall, wide, rotation, weight,
        italic, underline, strikeout, symbol, scale
    );
}