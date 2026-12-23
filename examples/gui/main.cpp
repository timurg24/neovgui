#include <raylib.h>
#include <vector>

#include "app.h"
#include "panel.h"
#include "input.h"

#include "controls/button.h"
#include "controls/label.h"
#include "controls/edit.h"
#include "controls/scroll.h"
#include "controls/progressbar.h"
#include "controls/list.h"
#include "controls/tab.h"
#include "controls/frame.h"

#include "platform/raylib/support.h"

class ExampleApp : public vgui::App
{
public:
    ExampleApp() : App(true, 1.25f) {}

    void main(int argc, char** argv) override {}
};

int main()
{
    InitWindow(1920, 1080, "NeoVGUI Control Gallery");
    SetTargetFPS(60);

    {
        ExampleApp app;

        vgui::Panel root(
            0, 0,
            static_cast<int>(GetScreenWidth() / app.getGuiScale()),
            static_cast<int>(GetScreenHeight() / app.getGuiScale())
        );

        root.setVisible(true);
        root.setPaintBackgroundEnabled(false);

        vgui::RaylibSurface surface(&root);

        std::vector<vgui::Panel*> attachedPanels;

        auto attach = [&](vgui::Panel& child, vgui::Panel& parent)
        {
            child.setParent(&parent);
            child.setVisible(true);

            attachedPanels.push_back(&child);
        };

        auto setupPanel = [&](vgui::Panel& panel)
        {
            attach(panel, root);
            panel.setBgColor(45, 45, 45, 0);
            panel.setPaintBackgroundEnabled(true);
        };

        // ==========================================
        // BUTTON CONTROLS
        // ==========================================

        vgui::Panel buttons(30, 30, 340, 310);
        setupPanel(buttons);

        vgui::Label buttonTitle("Button Controls", 20, 10, 300, 30);

        vgui::Button standard("Standard Button", 20, 50, 300, 35);
        vgui::ToggleButton toggle("Toggle Button", 20, 95, 300, 35);

        vgui::CheckButton fullscreen("Fullscreen", 20, 145, 300, 25);
        vgui::CheckButton vsync("Vertical Sync", 20, 180, 300, 25);

        vgui::ButtonGroup radioGroup;

        vgui::RadioButton low("Low Quality", 20, 220, 300, 25);
        vgui::RadioButton high("High Quality", 20, 255, 300, 25);

        low.setButtonGroup(&radioGroup);
        high.setButtonGroup(&radioGroup);

        high.setSelected(true);
        vsync.setSelected(true);

        attach(buttonTitle, buttons);
        attach(standard, buttons);
        attach(toggle, buttons);
        attach(fullscreen, buttons);
        attach(vsync, buttons);
        attach(low, buttons);
        attach(high, buttons);

        // ==========================================
        // SLIDERS AND SCROLLBARS
        // ==========================================

        vgui::Panel sliders(390, 30, 340, 310);
        setupPanel(sliders);

        vgui::Label sliderTitle("Sliders & Scrollbars", 20, 10, 300, 30);

        vgui::Label masterLabel("Master Volume", 20, 50, 240, 25);
        vgui::Slider master(20, 80, 240, 25, false);

        vgui::Label musicLabel("Music Volume", 20, 120, 240, 25);
        vgui::Slider music(20, 150, 240, 25, false);

        vgui::Slider verticalSlider(285, 50, 25, 125, true);

        vgui::Label scrollLabel("Horizontal Scrollbar", 20, 205, 300, 25);
        vgui::ScrollBar scrollbar(20, 240, 300, 25, false);

        master.setRange(0, 100);
        master.setValue(75);

        music.setRange(0, 100);
        music.setValue(40);

        verticalSlider.setRange(0, 100);
        verticalSlider.setValue(50);

        scrollbar.setRange(0, 100);
        scrollbar.setRangeWindow(20);
        scrollbar.setRangeWindowEnabled(true);
        scrollbar.setValue(25);

        attach(sliderTitle, sliders);
        attach(masterLabel, sliders);
        attach(master, sliders);
        attach(musicLabel, sliders);
        attach(music, sliders);
        attach(verticalSlider, sliders);
        attach(scrollLabel, sliders);
        attach(scrollbar, sliders);

        // ==========================================
        // LIST PANEL
        // ==========================================

        vgui::Panel lists(750, 30, 340, 310);
        setupPanel(lists);

        vgui::Label listTitle("Map Browser", 20, 10, 300, 30);
        vgui::ListPanel mapList(20, 50, 300, 240);

        mapList.addString("Industrial Complex");
        mapList.addString("Underground Facility");
        mapList.addString("Abandoned Warehouse");
        mapList.addString("Research Laboratory");
        mapList.addString("Desert Outpost");
        mapList.addString("Mountain Base");
        mapList.addString("City Center");
        mapList.addString("Railway Station");
        mapList.addString("Test Chamber");
        mapList.addString("Storage Facility");
        mapList.addString("Coastal Terminal");
        mapList.addString("Sandbox");
        mapList.addString("Laredo");
        mapList.addString("Frightened Town");
        mapList.addString("Sand");
        mapList.addString("Dystopia");

        attach(listTitle, lists);
        attach(mapList, lists);

        // ==========================================
        // EDIT PANEL
        // ==========================================

        vgui::Panel editor(1110, 30, 340, 310);
        setupPanel(editor);

        vgui::Label editorTitle("Text Editor", 20, 10, 300, 30);
        vgui::EditPanel textEditor(20, 50, 300, 240);

        const char* initialText =
            "NeoVGUI Text Editor\n"
            "\n"
            "This is an editable panel.\n"
            "Try using the keyboard.";

        for (const char* ch = initialText; *ch; ++ch)
        {
            if (*ch == '\n')
                textEditor.doCursorNewLine();
            else
                textEditor.doCursorInsertChar(*ch);
        }

        textEditor.setCursorBlink(true);

        attach(editorTitle, editor);
        attach(textEditor, editor);

        // ==========================================
        // PROGRESS BARS
        // ==========================================

        vgui::Panel progress(30, 360, 340, 260);
        setupPanel(progress);

        vgui::Label progressTitle("Progress Bars", 20, 10, 300, 30);

        vgui::Label progressLabel1("Master Volume", 20, 50, 300, 25);
        vgui::ProgressBar progress1(20);
        progress1.setPos(20, 80);
        progress1.setSize(300, 25);

        vgui::Label progressLabel2("Music Volume", 20, 120, 300, 25);
        vgui::ProgressBar progress2(20);
        progress2.setPos(20, 150);
        progress2.setSize(300, 25);

        vgui::Label progressLabel3("Animated Progress", 20, 190, 300, 25);
        vgui::ProgressBar progress3(20);
        progress3.setPos(20, 220);
        progress3.setSize(300, 25);

        attach(progressTitle, progress);
        attach(progressLabel1, progress);
        attach(progress1, progress);
        attach(progressLabel2, progress);
        attach(progress2, progress);
        attach(progressLabel3, progress);
        attach(progress3, progress);

        // ==========================================
        // TABBED PANEL
        // ==========================================

        vgui::Panel tabsContainer(390, 360, 600, 310);
        setupPanel(tabsContainer);

        vgui::Label tabsTitle("Tabbed Controls", 20, 10, 560, 30);
        vgui::TabPanel tabs(20, 50, 560, 240);

        attach(tabsTitle, tabsContainer);
        attach(tabs, tabsContainer);

        vgui::Panel* generalTab = tabs.addTab("General");
        vgui::Panel* graphicsTab = tabs.addTab("Graphics");
        vgui::Panel* audioTab = tabs.addTab("Audio");

        vgui::Label generalText("General Settings", 15, 15, 300, 30);
        vgui::CheckButton notifications(
            "Enable Notifications", 15, 60, 300, 30
        );

        attach(generalText, *generalTab);
        attach(notifications, *generalTab);

        vgui::Label graphicsText("Graphics Settings", 15, 15, 300, 30);
        vgui::CheckButton shadows("Enable Shadows", 15, 60, 300, 30);

        attach(graphicsText, *graphicsTab);
        attach(shadows, *graphicsTab);

        vgui::Label audioText("Audio Settings", 15, 15, 300, 30);
        vgui::Slider audioSlider(15, 60, 300, 25, false);

        audioSlider.setRange(0, 100);
        audioSlider.setValue(60);

        attach(audioText, *audioTab);
        attach(audioSlider, *audioTab);

        tabs.setSelectedTab(generalTab);

        // ==========================================
        // MOVABLE FRAME
        // ==========================================

        vgui::Frame frame(1010, 360, 440, 310);

        frame.setInternal(true);
        frame.setTitle("NeoVGUI Window");
        frame.setMoveable(true);
        frame.setSizeable(true);

        attach(frame, root);

        vgui::Label frameText(
            "Try moving or resizing this window.",
            15, 20, 350, 30
        );

        vgui::Button frameButton("Example Button", 15, 65, 200, 35);

        attach(frameText, *frame.getClient());
        attach(frameButton, *frame.getClient());

        // ==========================================
        // APPLICATION LOOP
        // ==========================================

        app.start();

        float animatedProgress = 0.0f;

        while (!WindowShouldClose())
        {
            app.handleInput(surface);

            // Update progress bars from slider values
            progress1.setProgress(master.getValue() / 100.0f);
            progress2.setProgress(music.getValue() / 100.0f);

            // Animated progress bar
            animatedProgress += GetFrameTime() * 0.2f;

            if (animatedProgress >= 1.0f)
                animatedProgress = 0.0f;

            progress3.setProgress(animatedProgress);

            BeginDrawing();
            ClearBackground(DARKGRAY);

            root.solveTraverse();
            root.repaint();
            root.paintTraverse();

            EndDrawing();
        }

        app.stop();

        // Detach stack-allocated panels in reverse order.
        for (auto it = attachedPanels.rbegin();
             it != attachedPanels.rend(); ++it)
        {
            (*it)->setParent(nullptr);
        }
    }

    CloseWindow();

    return 0;
}