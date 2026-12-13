#pragma once

#include <SFML/Graphics.hpp>

#include <cstdint>
#include <filesystem>
#include <vector>

class Simulation;

// Draws the simulation as one texture with one pixel per particle, stretched over the world area.
// That is a single texture upload and a single draw call per frame, however many particles there are.
class SimulationRenderer {
public:
    SimulationRenderer(int gridWidth, int gridHeight, unsigned particleSize);

    void update(const Simulation& simulation);
    void draw(sf::RenderTarget& target, bool showGrid) const;

    // Saves the world (without the UI) at full window resolution.
    bool saveScreenshot(const std::filesystem::path& path) const;

private:
    int gridWidth_;
    int gridHeight_;
    unsigned particleSize_;
    std::vector<std::uint8_t> pixels_;
    sf::Texture texture_;
    sf::VertexArray quad_;
    sf::VertexArray gridLines_; // built once, not every frame
};
