#include "Scenes.h"

#include <algorithm>
#include <cmath>

#include "Simulation.h"

void buildDemoScene(Simulation& simulation) {
    simulation.clear();

    const int w = simulation.width();
    const int h = simulation.height();

    // Rectangles are given as fractions of the world, so the scene fits any world size.
    // Each one is at least one cell thick, even in a tiny world.
    const auto fill = [&](float left, float top, float right, float bottom, ParticleType type) {
        const int x0 = static_cast<int>(std::lround(left * w));
        const int y0 = static_cast<int>(std::lround(top * h));
        const int x1 = std::max(x0 + 1, static_cast<int>(std::lround(right * w)));
        const int y1 = std::max(y0 + 1, static_cast<int>(std::lround(bottom * h)));
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x) simulation.place(x, y, type);
    };

    // Left: stone basin with water and a layer of oil, and a heap of sand about to fall in.
    fill(0.04f, 0.60f, 0.06f, 0.95f, ParticleType::Stone);
    fill(0.04f, 0.93f, 0.40f, 0.95f, ParticleType::Stone);
    fill(0.38f, 0.60f, 0.40f, 0.95f, ParticleType::Stone);
    fill(0.06f, 0.74f, 0.38f, 0.93f, ParticleType::Water);
    fill(0.06f, 0.68f, 0.38f, 0.74f, ParticleType::Oil);
    fill(0.14f, 0.06f, 0.28f, 0.22f, ParticleType::Sand);

    // Middle: a stone cup of acid, slowly eating its way through the bottom.
    fill(0.42f, 0.42f, 0.52f, 0.45f, ParticleType::Stone);
    fill(0.42f, 0.32f, 0.43f, 0.42f, ParticleType::Stone);
    fill(0.51f, 0.32f, 0.52f, 0.42f, ParticleType::Stone);
    fill(0.43f, 0.35f, 0.51f, 0.42f, ParticleType::Acid);

    // Right: a lava pit under a wooden bridge whose posts reach into the lava.
    fill(0.55f, 0.78f, 0.57f, 0.95f, ParticleType::Stone);
    fill(0.55f, 0.93f, 0.96f, 0.95f, ParticleType::Stone);
    fill(0.94f, 0.78f, 0.96f, 0.95f, ParticleType::Stone);
    fill(0.57f, 0.84f, 0.94f, 0.93f, ParticleType::Lava);
    fill(0.52f, 0.66f, 0.98f, 0.68f, ParticleType::Wood);
    fill(0.64f, 0.68f, 0.66f, 0.86f, ParticleType::Wood);
    fill(0.84f, 0.68f, 0.86f, 0.86f, ParticleType::Wood);

    // A wooden pole the fire can climb, up to a cloud of flammable gas under the ceiling.
    fill(0.92f, 0.12f, 0.93f, 0.66f, ParticleType::Wood);
    fill(0.62f, 0.02f, 0.99f, 0.10f, ParticleType::Gas);
}
