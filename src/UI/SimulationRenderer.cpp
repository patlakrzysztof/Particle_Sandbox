#include "SimulationRenderer.h"

#include <cstring>

#include "ParticleColors.h"

SimulationRenderer::SimulationRenderer(int gridWidth, int gridHeight, unsigned particleSize)
    : gridWidth_(gridWidth),
      gridHeight_(gridHeight),
      particleSize_(particleSize),
      pixels_(static_cast<std::size_t>(gridWidth) * gridHeight * 4, 0),
      texture_(sf::Vector2u(static_cast<unsigned>(gridWidth), static_cast<unsigned>(gridHeight))),
      quad_(sf::PrimitiveType::TriangleStrip, 4),
      gridLines_(sf::PrimitiveType::Lines) {
    const float width = static_cast<float>(gridWidth * particleSize);
    const float height = static_cast<float>(gridHeight * particleSize);
    const float texWidth = static_cast<float>(gridWidth);
    const float texHeight = static_cast<float>(gridHeight);

    quad_[0] = {{0.f, 0.f}, sf::Color::White, {0.f, 0.f}};
    quad_[1] = {{width, 0.f}, sf::Color::White, {texWidth, 0.f}};
    quad_[2] = {{0.f, height}, sf::Color::White, {0.f, texHeight}};
    quad_[3] = {{width, height}, sf::Color::White, {texWidth, texHeight}};

    if (particleSize < 3) return; // lines would cover the particles completely

    const sf::Color lineColor(255, 255, 255, 14);
    for (int x = 1; x < gridWidth; ++x) {
        const float px = static_cast<float>(x * particleSize) + 0.5f;
        gridLines_.append({{px, 0.f}, lineColor});
        gridLines_.append({{px, height}, lineColor});
    }
    for (int y = 1; y < gridHeight; ++y) {
        const float py = static_cast<float>(y * particleSize) + 0.5f;
        gridLines_.append({{0.f, py}, lineColor});
        gridLines_.append({{width, py}, lineColor});
    }
}

void SimulationRenderer::update(const Simulation& simulation) {
    paintPixels(simulation, pixels_);
    texture_.update(pixels_.data());
}

void SimulationRenderer::draw(sf::RenderTarget& target, bool showGrid) const {
    sf::RenderStates states;
    states.texture = &texture_;
    target.draw(quad_, states);

    if (showGrid && gridLines_.getVertexCount() > 0) target.draw(gridLines_);
}

bool SimulationRenderer::saveScreenshot(const std::filesystem::path& path) const {
    const unsigned width = static_cast<unsigned>(gridWidth_) * particleSize_;
    const unsigned height = static_cast<unsigned>(gridHeight_) * particleSize_;
    std::vector<std::uint8_t> scaled(static_cast<std::size_t>(width) * height * 4);

    for (unsigned y = 0; y < height; ++y) {
        const std::size_t sourceRow = static_cast<std::size_t>(y / particleSize_) * gridWidth_;
        for (unsigned x = 0; x < width; ++x) {
            const std::uint8_t* source = &pixels_[(sourceRow + x / particleSize_) * 4];
            std::memcpy(&scaled[(static_cast<std::size_t>(y) * width + x) * 4], source, 4);
        }
    }

    const sf::Image image(sf::Vector2u(width, height), scaled.data());
    return image.saveToFile(path);
}
