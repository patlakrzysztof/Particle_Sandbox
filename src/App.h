#pragma once

#include <SFML/Graphics.hpp>

#include <memory>
#include <optional>
#include <string>

#include "settings/Settings.h"
#include "simulation/Random.h"
#include "simulation/Simulation.h"
#include "UI/SimulationRenderer.h"

// One window: the world on the left, the ImGui control panel on the right.
class App {
public:
    App();
    ~App();

    App(const App&) = delete;
    App& operator=(const App&) = delete;

    void run();

private:
    // world
    void rebuildWorld();
    void stepSimulation();
    void drip();

    // input
    void processEvent(const sf::Event& event);
    std::optional<sf::Vector2i> cursorCell() const;
    void applyBrush();
    void paintStroke(sf::Vector2i from, sf::Vector2i to, bool erase);
    void paintCircle(int centerX, int centerY, bool erase);

    // drawing
    void drawUi();
    void drawMaterialPalette();
    void drawBrushPreview();
    void applyFrameLimit();
    void takeScreenshot();
    void showStatus(std::string message);

    Settings settings_;        // settings of the current world
    Settings pendingSettings_; // edited in the panel, applied with a button

    sf::RenderWindow window_;
    std::unique_ptr<Simulation> simulation_;
    std::unique_ptr<SimulationRenderer> renderer_;
    sf::Clock frameClock_;
    Random random_;

    // brush
    ParticleType brush_ = ParticleType::Sand;
    int brushRadius_ = 4;
    bool replaceMode_ = false;
    std::optional<sf::Vector2i> lastStrokeCell_;

    // source at the top of the world (the old "dripping sand", now for any material)
    bool dripping_ = false;
    ParticleType dripMaterial_ = ParticleType::Sand;

    // simulation control
    bool paused_ = false;
    bool stepRequested_ = false;
    int stepsPerFrame_ = 1;
    bool showGrid_ = false;
    bool vsync_ = false;
    int fpsLimit_ = 60;

    // requests from the panel, carried out outside the ImGui frame
    bool rebuildRequested_ = false;
    bool screenshotRequested_ = false;

    // stats
    float simulationMs_ = 0.f;
    std::string statusMessage_;
    float statusTimeLeft_ = 0.f;
};
