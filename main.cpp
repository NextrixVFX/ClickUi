#include <includes.h>

using namespace UI::Primitives;

static Vector2<float> mainSectionPos = { 50.0f, 100.0f };
static Vector2<float> aimbotSectionPos = { 400.0f, 100.0f };
static Vector2<float> visualsSectionPos = { 750.0f, 100.0f };
static Vector2<float> worldSectionPos = { 1100.0f, 100.0f };
static Vector2<float> exploitsSectionPos = { 1450.0f, 100.0f };

static bool combatModuleEnabled = true;
static bool visualsModuleEnabled = true;
static bool worldModuleEnabled = true;
static bool exploitsModuleEnabled = true;
static bool settingsModuleEnabled = false;
static bool aboutModuleEnabled = false;

static bool aimbotEnabled = false;
static bool triggerbotEnabled = false;
static bool rapidfireEnabled = false;

static bool espEnabled = false;
static bool linesEnabled = false;

int main()
{
	ClickUI ui = ClickUI(360);

	ui.Initialize("super hacker");

    bool running = true;
    int frameCount = 0;
    double totalTime = 0.0;

    Color<uint8_t> moduleColor = { 25, 25, 25, 255 };
    Color<uint8_t> toggleColor = { 20, 20, 20, 255 };

    UI::Elements::Section combatSection(&ui, "Combat", aimbotSectionPos, { 300, 500 }, { 20, 20, 20, 60 });
    {
        combatSection.AddModifiers(true, true);

        combatSection.AddToggle("Aimbot", toggleColor, aimbotEnabled);

        combatSection.AddToggle("Triggerbot", toggleColor, triggerbotEnabled);

        combatSection.AddToggle("Rapidfire", toggleColor, rapidfireEnabled, true);

    }

    UI::Elements::Section visualsSection(&ui, "Visuals", visualsSectionPos, { 300, 500 }, { 20, 20, 20, 60 });
    {
        visualsSection.AddModifiers(true, true);

        visualsSection.AddToggle("ESP", toggleColor, espEnabled);

        visualsSection.AddToggle("Lines", toggleColor, linesEnabled, true);

    }

    UI::Elements::Section worldSection(&ui, "World", worldSectionPos, { 300, 500 }, { 20, 20, 20, 60 });
    {
        worldSection.AddModifiers(true, true);
    }

    UI::Elements::Section exploitsSection(&ui, "Exploits", exploitsSectionPos, { 300, 500 }, { 20, 20, 20, 60 });
    {
		exploitsSection.AddModifiers(true, true);
    }

    UI::Elements::Section mainSection(&ui, "Client", mainSectionPos, { 300, 500 }, { 20, 20, 20, 60 });
    {
        mainSection.AddModifiers(true, false, true);

        mainSection.AddDivider("FEATURES");

        mainSection.AddModule("Combat", moduleColor, combatModuleEnabled, [&](bool toggled) {
            combatSection.visible = toggled;
        });

        mainSection.AddModule("Visuals", moduleColor, visualsModuleEnabled, [&](bool toggled) {
            visualsSection.visible = toggled;
        });

        mainSection.AddModule("World", moduleColor, worldModuleEnabled, [&](bool toggled) {
            worldSection.visible = toggled;
        });

        mainSection.AddModule("Exploits", moduleColor, exploitsModuleEnabled, [&](bool toggled) {
            exploitsSection.visible = toggled;
        });

        mainSection.AddDivider("MISC");

        mainSection.AddModule("Settings", moduleColor, settingsModuleEnabled, [&](bool toggled) {

        });

        mainSection.AddModule("About", moduleColor, aboutModuleEnabled, [&](bool toggled) {

        }, true);

        mainSection.AddDivider("v0.0.1");
    }

    // UI::Effects::GPUBlur::Initialize(ui.renderer);

    while (running)
    {
        auto start = std::chrono::high_resolution_clock::now();

        ui.PollEvents(running);

        ui.ClearScreen();

		mainSection.Render();
		combatSection.Render();
		visualsSection.Render();
		worldSection.Render();
        exploitsSection.Render();

        ui.RenderScreen();

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

        double frameTime = duration.count() / 1000.0;
        totalTime += frameTime;
        frameCount++;

        if (frameCount % 360 == 0) {
            std::cout << "Average frame time: " << totalTime / frameCount << " ms ("
                << 1000.0 / (totalTime / frameCount) << " FPS)" << std::endl;
        }
    }

    UI::Elements::Image::ClearCache(ui.renderer);

	ui.Finalize();
}
