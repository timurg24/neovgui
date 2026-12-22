#include <raylib.h>

#include "app.h"
#include "panel.h"
#include "input.h"
#include "controls/button.h"
#include "controls/label.h"
#include "platform/raylib/support.h"

class ExampleApp : public vgui::App
{
public:
    ExampleApp() : App(true) {}

    void main(int argc, char** argv) override {}
};

int main()
{
    InitWindow(1920, 1080, "NeoVGUI Example");
    SetTargetFPS(60);

    {
        ExampleApp app;

        // Root panel
        vgui::Panel root(0, 0, 800, 600);

        root.setVisible(true);
        root.setPaintBackgroundEnabled(false);

        // Surface
        vgui::RaylibSurface surface(&root);
        surface.scale = 2.0f;

        // Main panel
        vgui::Panel panel(100, 100, 400, 250);

        panel.setParent(&root);
        panel.setBgColor(45, 45, 45, 0);
        panel.setPaintBackgroundEnabled(true);
        panel.setVisible(true);

        // Label
        vgui::Label label("Hello, NeoVGUI!", 20, 20, 300, 30);

        label.setParent(&panel);
        label.setVisible(true);

        // Button
        vgui::Button button("Click me", 20, 70, 140, 35);

        button.setParent(&panel);
        button.setVisible(true);

        app.start();

        while (!WindowShouldClose())
        {
            // Mouse position
            ::Vector2 mouse = GetMousePosition();

            app.internalCursorMoved(
                static_cast<int>(mouse.x / surface.scale),
                static_cast<int>(mouse.y / surface.scale),
                &surface
            );

            // Mouse input
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                app.internalMousePressed(
                    vgui::MOUSE_LEFT, &surface
                );
            }

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                app.internalMouseReleased(
                    vgui::MOUSE_LEFT, &surface
                );
            }

            BeginDrawing();
            ClearBackground(DARKGRAY);

            root.solveTraverse();
            root.repaint();
            root.paintTraverse();

            EndDrawing();
        }

        app.stop();

        // Detach stack-allocated controls before destruction
        button.setParent(nullptr);
        label.setParent(nullptr);
        panel.setParent(nullptr);
    }

    CloseWindow();

    return 0;
}